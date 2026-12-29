param([switch]$SelfTest)
$ErrorActionPreference = 'Stop'

function Get-ScriptPaths([string]$RemoteScripts) {
    $remote = [System.IO.Path]::GetFullPath($RemoteScripts).TrimEnd('\', '/')
    if ([System.IO.Path]::GetFileName($remote) -ine 'MIDI Remote Scripts') {
        throw 'Выберите папку MIDI Remote Scripts.'
    }
    $resources = [System.IO.Directory]::GetParent($remote)
    if ($null -eq $resources -or $resources.Name -ine 'Resources') {
        throw 'Папка MIDI Remote Scripts должна находиться внутри Resources установленного Ableton Live.'
    }
    if (-not (Test-Path -LiteralPath $remote -PathType Container)) {
        throw 'Папка MIDI Remote Scripts не найдена.'
    }
    return @{ Active = (Join-Path $remote 'APC_mini_mk2'); Backup = (Join-Path $resources.FullName 'LAV-APC-mini-mk2-backup') }
}

function Get-ScriptState([string]$RemoteScripts) {
    $p = Get-ScriptPaths $RemoteScripts
    $active = Test-Path -LiteralPath $p.Active -PathType Container
    $backup = Test-Path -LiteralPath $p.Backup -PathType Container
    if ($active -and $backup) { return 'Conflict' }
    if ($active) {
        if (-not ((Test-Path -LiteralPath (Join-Path $p.Active '__init__.pyc') -PathType Leaf) -or (Test-Path -LiteralPath (Join-Path $p.Active '__init__.py') -PathType Leaf))) { return 'Incomplete' }
        return 'Ableton'
    }
    if ($backup) {
        if (-not ((Test-Path -LiteralPath (Join-Path $p.Backup '__init__.pyc') -PathType Leaf) -or (Test-Path -LiteralPath (Join-Path $p.Backup '__init__.py') -PathType Leaf))) { return 'Incomplete' }
        return 'LAV'
    }
    return 'Missing'
}

function Set-ScriptMode([string]$RemoteScripts, [string]$Mode, [switch]$SkipProcessCheck) {
    if (-not $SkipProcessCheck) {
        $live = @(Get-Process -ErrorAction SilentlyContinue | Where-Object { $_.ProcessName -match '^Ableton Live( |$)' })
        if ($live.Count -gt 0) { throw 'Сначала полностью закройте Ableton Live, затем переключите режим.' }
    }
    $p = Get-ScriptPaths $RemoteScripts
    $state = Get-ScriptState $RemoteScripts
    if ($state -eq 'Conflict') { throw 'Найдены одновременно оригинал и резервная копия. Ничего не изменено: проверьте обе папки вручную.' }
    if ($state -eq 'Incomplete') { throw 'Скрипт APC неполный: не найден __init__.pyc или __init__.py. Ничего не изменено.' }
    if ($state -eq 'Missing') { throw 'Скрипт APC не найден. Если вы удалили его вручную, сначала восстановите Ableton Live или скрипт из оригинальной резервной копии.' }
    if ($Mode -notin @('LAV', 'Ableton')) { throw 'Неизвестный режим.' }
    if ($state -eq $Mode) { return }
    $source = if ($Mode -eq 'LAV') { $p.Active } else { $p.Backup }
    $dest = if ($Mode -eq 'LAV') { $p.Backup } else { $p.Active }
    $item = Get-Item -LiteralPath $source -Force
    if (($item.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) { throw 'Папка скрипта является ссылкой. Для безопасности переключение отменено.' }
    if (Test-Path -LiteralPath $dest) { throw 'Целевая папка уже существует. Ничего не изменено.' }
    [System.IO.Directory]::Move($source, $dest)
}

if ($SelfTest) {
    $tempRoot = Join-Path ([System.IO.Path]::GetTempPath()) ('LAV-APC-Switch-test-' + [guid]::NewGuid().ToString('N'))
    try {
        $remote = Join-Path (Join-Path $tempRoot 'Resources') 'MIDI Remote Scripts'
        $original = Join-Path $remote 'APC_mini_mk2'
        New-Item -ItemType Directory -Path $original -Force | Out-Null
        [System.IO.File]::WriteAllText((Join-Path $original '__init__.pyc'), 'fixture')
        if ((Get-ScriptState $remote) -ne 'Ableton') { throw 'Initial state failed' }
        Set-ScriptMode $remote 'LAV' -SkipProcessCheck
        if ((Get-ScriptState $remote) -ne 'LAV') { throw 'Disable failed' }
        Set-ScriptMode $remote 'LAV' -SkipProcessCheck
        Set-ScriptMode $remote 'Ableton' -SkipProcessCheck
        if ((Get-ScriptState $remote) -ne 'Ableton') { throw 'Restore failed' }
        if ([System.IO.File]::ReadAllText((Join-Path $original '__init__.pyc')) -ne 'fixture') { throw 'Original changed' }
        $backup = (Get-ScriptPaths $remote).Backup
        New-Item -ItemType Directory -Path $backup | Out-Null
        $blocked = $false
        try { Set-ScriptMode $remote 'LAV' -SkipProcessCheck } catch { $blocked = $true }
        if (-not $blocked -or -not (Test-Path -LiteralPath $original)) { throw 'Conflict guard failed' }
        Write-Output 'APC switch: disable, restore, data preservation and conflict guard passed.'
    } finally {
        if (Test-Path -LiteralPath $tempRoot) { Remove-Item -LiteralPath $tempRoot -Recurse -Force }
    }
    exit 0
}

Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing
[System.Windows.Forms.Application]::EnableVisualStyles()
$form = New-Object System.Windows.Forms.Form
$form.Text = 'LAV - переключатель APC mini mk2'
$form.StartPosition = 'CenterScreen'
$form.ClientSize = New-Object System.Drawing.Size(660, 390)
$form.FormBorderStyle = 'FixedDialog'
$form.MaximizeBox = $false
$form.Font = New-Object System.Drawing.Font('Segoe UI', 10)

$title = New-Object System.Windows.Forms.Label
$title.Text = 'Переключение APC mini mk2'
$title.Font = New-Object System.Drawing.Font('Segoe UI', 14, [System.Drawing.FontStyle]::Bold)
$title.AutoSize = $true
$title.Location = New-Object System.Drawing.Point(20, 18)
$form.Controls.Add($title)

$info = New-Object System.Windows.Forms.Label
$info.Text = "Закройте Ableton Live перед переключением. Скрипт APC сохраняется целиком и может быть возвращён."
$info.Location = New-Object System.Drawing.Point(22, 58)
$info.Size = New-Object System.Drawing.Size(615, 44)
$form.Controls.Add($info)

$versions = New-Object System.Windows.Forms.ComboBox
$versions.DropDownStyle = 'DropDownList'
$versions.Location = New-Object System.Drawing.Point(22, 110)
$versions.Size = New-Object System.Drawing.Size(490, 30)
$versions.DisplayMember = 'Label'
$form.Controls.Add($versions)

$browse = New-Object System.Windows.Forms.Button
$browse.Text = 'Обзор...'
$browse.Location = New-Object System.Drawing.Point(522, 108)
$browse.Size = New-Object System.Drawing.Size(115, 32)
$form.Controls.Add($browse)

$status = New-Object System.Windows.Forms.Label
$status.Location = New-Object System.Drawing.Point(22, 155)
$status.Size = New-Object System.Drawing.Size(615, 82)
$form.Controls.Add($status)

$lav = New-Object System.Windows.Forms.Button
$lav.Text = 'Режим LAV'
$lav.Location = New-Object System.Drawing.Point(22, 250)
$lav.Size = New-Object System.Drawing.Size(190, 45)
$form.Controls.Add($lav)

$ableton = New-Object System.Windows.Forms.Button
$ableton.Text = 'Вернуть Ableton'
$ableton.Location = New-Object System.Drawing.Point(225, 250)
$ableton.Size = New-Object System.Drawing.Size(190, 45)
$form.Controls.Add($ableton)

$footnote = New-Object System.Windows.Forms.Label
$footnote.Text = 'Режим LAV отключает только штатный APC mini mk2. После переключения запустите Ableton.'
$footnote.Location = New-Object System.Drawing.Point(22, 310)
$footnote.Size = New-Object System.Drawing.Size(615, 50)
$form.Controls.Add($footnote)

function Add-Location([string]$Remote) {
    $p = Get-ScriptPaths $Remote
    $full = [System.IO.Path]::GetFullPath($Remote)
    foreach ($item in $versions.Items) { if ($item.Path -ieq $full) { $versions.SelectedItem = $item; return } }
    $liveDir = [System.IO.Directory]::GetParent([System.IO.Directory]::GetParent($full).FullName).Name
    $entry = [pscustomobject]@{ Label = "$liveDir  —  $full"; Path = $full }
    [void]$versions.Items.Add($entry)
    $versions.SelectedItem = $entry
}
function Update-Status {
    $lav.Enabled = $false; $ableton.Enabled = $false
    if ($null -eq $versions.SelectedItem) { $status.Text = 'Ableton не найден. Нажмите «Обзор...» и выберите папку MIDI Remote Scripts.'; return }
    try {
        $state = Get-ScriptState $versions.SelectedItem.Path
        switch ($state) {
            'Ableton' { $status.Text = 'Сейчас: штатный скрипт Ableton включён. Режим LAV временно переместит его в резервную папку.'; $lav.Enabled = $true }
            'LAV' { $status.Text = 'Сейчас: режим LAV. Оригинальный скрипт сохранён и может быть возвращён.'; $ableton.Enabled = $true }
            'Missing' { $status.Text = 'Скрипт APC и резервная копия не найдены. Если скрипт был удалён ранее, сначала восстановите его из оригинала или установщика Ableton.' }
            'Incomplete' { $status.Text = 'Папка скрипта неполная: отсутствует __init__.pyc или __init__.py. Ничего не меняем.' }
            'Conflict' { $status.Text = 'Найдены и скрипт, и резервная копия. Проверьте обе папки вручную: ничего не перезаписано.' }
        }
    } catch { $status.Text = $_.Exception.Message }
}
$versions.Add_SelectedIndexChanged({ Update-Status })
$browse.Add_Click({
    $dialog = New-Object System.Windows.Forms.FolderBrowserDialog
    $dialog.Description = 'Выберите папку Ableton Live\Resources\MIDI Remote Scripts'
    if ($dialog.ShowDialog() -eq [System.Windows.Forms.DialogResult]::OK) {
        try { Add-Location $dialog.SelectedPath } catch { [System.Windows.Forms.MessageBox]::Show($_.Exception.Message, 'LAV') | Out-Null }
    }
    $dialog.Dispose()
})
function Change-Mode([string]$Mode) {
    if ($null -eq $versions.SelectedItem) { return }
    try {
        Set-ScriptMode $versions.SelectedItem.Path $Mode
        Update-Status
        [System.Windows.Forms.MessageBox]::Show('Готово. Теперь можно запустить Ableton Live.', 'LAV') | Out-Null
    } catch {
        $message = $_.Exception.Message + "`r`n`r`nЕсли доступ запрещён, запустите LAV-APC-Switch.cmd от имени администратора."
        [System.Windows.Forms.MessageBox]::Show($message, 'Переключение не выполнено') | Out-Null
        Update-Status
    }
}
$lav.Add_Click({ Change-Mode 'LAV' })
$ableton.Add_Click({ Change-Mode 'Ableton' })
$abletonRoot = Join-Path $env:ProgramData 'Ableton'
if (Test-Path -LiteralPath $abletonRoot -PathType Container) {
    Get-ChildItem -LiteralPath $abletonRoot -Directory -ErrorAction SilentlyContinue | ForEach-Object {
        $candidate = Join-Path (Join-Path $_.FullName 'Resources') 'MIDI Remote Scripts'
        if (Test-Path -LiteralPath $candidate -PathType Container) { try { Add-Location $candidate } catch {} }
    }
}
Update-Status
[void]$form.ShowDialog()
