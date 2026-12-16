cmd_Release/obj.target/engine/native/engine.o := c++ -o Release/obj.target/engine/native/engine.o ../native/engine.cpp '-DNODE_GYP_MODULE_NAME=engine' '-DUSING_UV_SHARED=1' '-DUSING_V8_SHARED=1' '-DV8_DEPRECATION_WARNINGS=1' '-D_GLIBCXX_USE_CXX11_ABI=1' '-D_FILE_OFFSET_BITS=64' '-D_DARWIN_USE_64_BIT_INODE=1' '-D_LARGEFILE_SOURCE' '-DNAPI_DISABLE_CPP_EXCEPTIONS' '-DASIO_STANDALONE=1' '-DASIO_NO_TYPEID=1' '-DASIO_VERSION_NAMESPACE=link_asio' '-DLINK_PLATFORM_UNIX=1' '-DLINK_PLATFORM_MACOSX=1' '-D__MACOSX_CORE__' '-DBUILDING_NODE_EXTENSION' -I/Users/antonaristov/Library/Caches/node-gyp/24.8.0/include/node -I/Users/antonaristov/Library/Caches/node-gyp/24.8.0/src -I/Users/antonaristov/Library/Caches/node-gyp/24.8.0/deps/openssl/config -I/Users/antonaristov/Library/Caches/node-gyp/24.8.0/deps/openssl/openssl/include -I/Users/antonaristov/Library/Caches/node-gyp/24.8.0/deps/uv/include -I/Users/antonaristov/Library/Caches/node-gyp/24.8.0/deps/zlib -I/Users/antonaristov/Library/Caches/node-gyp/24.8.0/deps/v8/include -I/Users/antonaristov/Desktop/projects/lav/node_modules/node-addon-api -I../vendor/link/include -I../vendor/link/modules/asio-standalone/include -I../vendor/rtmidi  -O3 -gdwarf-2 -fno-strict-aliasing -mmacosx-version-min=13.5 -arch arm64 -Wall -Wendif-labels -W -Wno-unused-parameter -std=c++17 -stdlib=libc++ -fno-rtti -MMD -MF ./Release/.deps/Release/obj.target/engine/native/engine.o.d.raw   -c
Release/obj.target/engine/native/engine.o: ../native/engine.cpp \
  /Users/antonaristov/Desktop/projects/lav/node_modules/node-addon-api/napi.h \
  /Users/antonaristov/Library/Caches/node-gyp/24.8.0/include/node/node_api.h \
  /Users/antonaristov/Library/Caches/node-gyp/24.8.0/include/node/js_native_api.h \
  /Users/antonaristov/Library/Caches/node-gyp/24.8.0/include/node/js_native_api_types.h \
  /Users/antonaristov/Library/Caches/node-gyp/24.8.0/include/node/node_api_types.h \
  /Users/antonaristov/Desktop/projects/lav/node_modules/node-addon-api/napi-inl.h \
  /Users/antonaristov/Desktop/projects/lav/node_modules/node-addon-api/napi-inl.deprecated.h \
  ../vendor/link/include/ableton/Link.hpp \
  ../vendor/link/include/ableton/link/ApiConfig.hpp \
  ../vendor/link/include/ableton/platforms/Config.hpp \
  ../vendor/link/include/ableton/link/Controller.hpp \
  ../vendor/link/include/ableton/discovery/Service.hpp \
  ../vendor/link/include/ableton/discovery/PeerGateways.hpp \
  ../vendor/link/include/ableton/discovery/AsioTypes.hpp \
  ../vendor/link/include/ableton/platforms/asio/AsioWrapper.hpp \
  ../vendor/link/modules/asio-standalone/include/asio.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/any_completion_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/config.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/version.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/allocator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/type_traits.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/invocable_archetype.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/push_options.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/pop_options.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/equality_comparable.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/execute_member.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/is_applicable_property.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/query_static_constexpr_member.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/static_query.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/any_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/assert.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/atomic_count.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/cstddef.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/executor_function.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/handler_alloc_helpers.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/memory.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/cstdint.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/throw_exception.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/recycling_allocator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/thread_context.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/call_stack.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/noncopyable.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/tss_ptr.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/keyword_tss_ptr.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/thread_context.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/thread_info_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/multiple_exceptions.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/associated_allocator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/associator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/functional.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/non_const_lvalue.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/scoped_ptr.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/bad_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/blocking.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/prefer.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/prefer_free.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/prefer_member.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/require_free.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/require_member.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/static_require.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/query.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/query_member.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/query_free.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/require.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/blocking_adaptation.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/event.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/posix_event.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/posix_event.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/throw_error.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/error_code.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/error_code.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/local_free_on_block_exit.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/socket_types.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/error.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/system_error.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/error.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/throw_error.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/mutex.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/posix_mutex.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/scoped_lock.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/posix_mutex.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/context.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/context_as.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/inline_exception_handling.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/mapping.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/occupancy.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/outstanding_work.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/prefer_only.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution/relationship.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/any_completion_executor.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/any_completion_handler.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/any_io_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/execution_context.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/execution_context.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/handler_type_requirements.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/async_result.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/default_completion_token.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/deferred.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/utility.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/deferred.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/service_registry.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/service_registry.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/service_registry.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/execution_context.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/any_io_executor.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/associated_cancellation_slot.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/cancellation_signal.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/cancellation_type.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/cancellation_signal.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/associated_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/inline_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/is_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/is_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/associated_immediate_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/cancellation_state.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/recycling_allocator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/append.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/append.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/handler_cont_helpers.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/handler_continuation_hook.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/initiation_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/as_tuple.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/as_tuple.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/awaitable.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_datagram_socket.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_socket.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/io_object_impl.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/io_context.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/chrono.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/concurrency_hint.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/wrapped_handler.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/bind_handler.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/initiate_dispatch.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/work_dispatcher.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/executor_work_guard.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/scheduler.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/conditionally_enabled_event.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/conditionally_enabled_mutex.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/null_event.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/null_event.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/op_queue.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/scheduler_operation.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/handler_tracking.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/handler_tracking.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/scheduler_task.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/thread.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/posix_thread.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/posix_thread.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/scheduler.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/config.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/config.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/config.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/limits.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/scheduler_thread_info.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/signal_blocker.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/posix_signal_blocker.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/kqueue_reactor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/object_pool.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactor_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/operation.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/select_interrupter.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/pipe_select_interrupter.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/pipe_select_interrupter.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/slim_mutex.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/timer_queue_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/timer_queue_set.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/timer_queue_set.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/wait_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/kqueue_reactor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/kqueue_reactor.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/io_context.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/completion_handler.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/fenced_block.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/std_fenced_block.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/handler_work.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/executor_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/io_context.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/post.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/initiate_post.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/socket_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/io_control.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/socket_option.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/buffer.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/array_fwd.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/string_view.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/is_contiguous_iterator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/is_buffer_sequence.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/buffer_sequence_adapter.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/registered_buffer.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/buffer_sequence_adapter.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_null_buffers_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_accept_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/socket_holder.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/socket_ops.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/socket_ops.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_connect_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_recvfrom_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_sendto_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_service_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_recv_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_recvmsg_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_send_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_wait_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/reactive_socket_service_base.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_file.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_io_object.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_random_access_file.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_raw_socket.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_readable_pipe.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/reactive_descriptor_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/descriptor_ops.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/descriptor_ops.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/descriptor_read_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/dispatch.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/descriptor_write_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/posix/descriptor_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/reactive_descriptor_service.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_seq_packet_socket.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_serial_port.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/serial_port_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/serial_port_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/serial_port_base.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/posix_serial_port_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/posix_serial_port_service.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_signal_set.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/signal_set_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/signal_set_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/signal_handler.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/signal_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/signal_set_service.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/static_mutex.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/posix_static_mutex.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_socket_acceptor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_socket_iostream.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_socket_streambuf.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_stream_socket.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/steady_timer.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_waitable_timer.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/chrono_time_traits.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/deadline_timer_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/timer_queue.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/date_time_fwd.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/timer_scheduler.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/timer_scheduler_fwd.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/wait_handler.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/wait_traits.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_stream_file.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_streambuf.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_streambuf_fwd.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/basic_writable_pipe.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/bind_allocator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/bind_cancellation_slot.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/bind_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/uses_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/bind_immediate_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/buffer_registration.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/buffered_read_stream_fwd.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/buffered_read_stream.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/buffer_resize_guard.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/buffered_stream_storage.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/buffered_read_stream.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/buffered_stream_fwd.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/buffered_stream.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/buffered_write_stream.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/buffered_write_stream_fwd.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/completion_condition.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/write.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/write.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/base_from_cancellation_state.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/base_from_completion_cond.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/consuming_buffers.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/dependent_type.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/buffered_write_stream.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/buffers_iterator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/cancel_after.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/cancel_after.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/timed_cancel_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/completion_payload.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/completion_message.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/completion_payload_handler.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/cancel_at.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/cancel_at.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/co_composed.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/co_spawn.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/compose.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/composed.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/composed_work.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/system_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/system_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/global.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/posix_global.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/system_context.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/thread_group.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/system_context.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/system_context.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/connect.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/connect.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/connect_pipe.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/connect_pipe.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/connect_pipe.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/consign.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/consign.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/coroutine.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/defer.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/initiate_defer.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detached.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/detached.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/disposition.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/file_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/generic/basic_endpoint.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/generic/detail/endpoint.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/generic/detail/impl/endpoint.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/generic/datagram_protocol.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/generic/raw_protocol.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/generic/seq_packet_protocol.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/generic/stream_protocol.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/high_resolution_timer.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/immediate.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/inline_or_executor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/io_context_strand.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/strand_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/strand_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/strand_service.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/address.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/address_v4.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/array.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/winsock_init.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/address_v4.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/address_v4.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/address_v6.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/address_v6.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/address_v6.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/bad_address_cast.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/address.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/address.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/address_v4_iterator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/address_v4_range.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/address_v6_iterator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/address_v6_range.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/network_v4.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/network_v4.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/network_v4.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/network_v6.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/network_v6.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/network_v6.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/basic_endpoint.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/detail/endpoint.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/detail/impl/endpoint.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/basic_endpoint.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver_iterator.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver_entry.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver_query.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/resolver_query_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/resolver_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver_results.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/resolver_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/resolve_endpoint_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/resolve_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/resolve_query_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/resolver_service_base.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/resolver_thread_pool.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/resolver_thread_pool.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/resolver_service_base.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/host_name.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/impl/host_name.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/icmp.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/multicast.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/detail/socket_option.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/tcp.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/udp.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/unicast.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/ip/v6_only.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/is_read_buffered.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/is_write_buffered.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/local/basic_endpoint.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/local/detail/endpoint.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/local/detail/impl/endpoint.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/local/connect_pair.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/local/datagram_protocol.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/local/seq_packet_protocol.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/local/stream_protocol.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/packaged_task.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/future.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/placeholders.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/posix/basic_descriptor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/posix/basic_stream_descriptor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/posix/descriptor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/posix/stream_descriptor.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/prepend.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/prepend.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/random_access_file.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/read.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/read.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/read_at.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/read_at.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/read_until.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/regex_fwd.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/read_until.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/readable_pipe.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/redirect_disposition.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/redirect_disposition.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/redirect_error.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/redirect_error.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/require_concept.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/require_concept_member.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/require_concept_free.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/traits/static_require_concept.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/serial_port.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/signal_set.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/static_thread_pool.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/thread_pool.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/thread_pool.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/blocking_executor_op.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/thread_pool.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/strand.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/strand_executor_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/strand_executor_service.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/detail/impl/strand_executor_service.ipp \
  ../vendor/link/modules/asio-standalone/include/asio/stream_file.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/streambuf.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/system_timer.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/this_coro.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/thread.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/use_awaitable.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/use_future.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/use_future.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/windows/basic_object_handle.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/windows/basic_overlapped_handle.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/windows/basic_random_access_handle.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/windows/basic_stream_handle.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/windows/object_handle.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/windows/overlapped_handle.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/windows/overlapped_ptr.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/windows/random_access_handle.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/windows/stream_handle.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/writable_pipe.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/write_at.hpp \
  ../vendor/link/modules/asio-standalone/include/asio/impl/write_at.hpp \
  ../vendor/link/include/ableton/discovery/InterfaceScanner.hpp \
  ../vendor/link/include/ableton/util/Injected.hpp \
  ../vendor/link/include/ableton/link/ClientSessionTimelines.hpp \
  ../vendor/link/include/ableton/link/GhostXForm.hpp \
  ../vendor/link/include/ableton/link/Timeline.hpp \
  ../vendor/link/include/ableton/discovery/NetworkByteStreamSerializable.hpp \
  ../vendor/link/include/ableton/platforms/darwin/Darwin.hpp \
  ../vendor/link/include/ableton/link/Beats.hpp \
  ../vendor/link/include/ableton/link/Tempo.hpp \
  ../vendor/link/include/ableton/link/Gateway.hpp \
  ../vendor/link/include/ableton/discovery/PeerGateway.hpp \
  ../vendor/link/include/ableton/discovery/UdpMessenger.hpp \
  ../vendor/link/include/ableton/discovery/IpInterface.hpp \
  ../vendor/link/include/ableton/discovery/MessageTypes.hpp \
  ../vendor/link/include/ableton/discovery/v1/Messages.hpp \
  ../vendor/link/include/ableton/discovery/Payload.hpp \
  ../vendor/link/include/ableton/util/SafeAsyncHandler.hpp \
  ../vendor/link/include/ableton/link/MeasurementService.hpp \
  ../vendor/link/include/ableton/link/LinearRegression.hpp \
  ../vendor/link/include/ableton/link/Measurement.hpp \
  ../vendor/link/include/ableton/link/PayloadEntries.hpp \
  ../vendor/link/include/ableton/link/PeerState.hpp \
  ../vendor/link/include/ableton/link/EndpointV4.hpp \
  ../vendor/link/include/ableton/link/EndpointV6.hpp \
  ../vendor/link/include/ableton/link/NodeState.hpp \
  ../vendor/link/include/ableton/link/ArrangementTimeline.hpp \
  ../vendor/link/include/ableton/link/NodeId.hpp \
  ../vendor/link/include/ableton/link/SessionId.hpp \
  ../vendor/link/include/ableton/link/StartStopState.hpp \
  ../vendor/link/include/ableton/link/v1/Messages.hpp \
  ../vendor/link/include/ableton/link/Median.hpp \
  ../vendor/link/include/ableton/link/PingResponder.hpp \
  ../vendor/link/include/ableton/link/Peers.hpp \
  ../vendor/link/include/ableton/link/SessionState.hpp \
  ../vendor/link/include/ableton/util/TripleBuffer.hpp \
  ../vendor/link/include/ableton/link/Sessions.hpp \
  ../vendor/link/include/ableton/link/SessionController.hpp \
  ../vendor/link/include/ableton/util/Log.hpp \
  ../vendor/link/include/ableton/platforms/asio/Context.hpp \
  ../vendor/link/include/ableton/platforms/asio/AsioTimer.hpp \
  ../vendor/link/include/ableton/platforms/asio/LockFreeCallbackDispatcher.hpp \
  ../vendor/link/include/ableton/platforms/asio/Socket.hpp \
  ../vendor/link/include/ableton/platforms/darwin/Clock.hpp \
  ../vendor/link/include/ableton/platforms/darwin/ThreadFactory.hpp \
  ../vendor/link/include/ableton/platforms/posix/ScanIpIfAddrs.hpp \
  ../vendor/link/include/ableton/platforms/stl/Random.hpp \
  ../vendor/link/include/ableton/Link.ipp \
  ../vendor/link/include/ableton/link/Phase.hpp \
  ../vendor/rtmidi/RtMidi.h
../native/engine.cpp:
/Users/antonaristov/Desktop/projects/lav/node_modules/node-addon-api/napi.h:
/Users/antonaristov/Library/Caches/node-gyp/24.8.0/include/node/node_api.h:
/Users/antonaristov/Library/Caches/node-gyp/24.8.0/include/node/js_native_api.h:
/Users/antonaristov/Library/Caches/node-gyp/24.8.0/include/node/js_native_api_types.h:
/Users/antonaristov/Library/Caches/node-gyp/24.8.0/include/node/node_api_types.h:
/Users/antonaristov/Desktop/projects/lav/node_modules/node-addon-api/napi-inl.h:
/Users/antonaristov/Desktop/projects/lav/node_modules/node-addon-api/napi-inl.deprecated.h:
../vendor/link/include/ableton/Link.hpp:
../vendor/link/include/ableton/link/ApiConfig.hpp:
../vendor/link/include/ableton/platforms/Config.hpp:
../vendor/link/include/ableton/link/Controller.hpp:
../vendor/link/include/ableton/discovery/Service.hpp:
../vendor/link/include/ableton/discovery/PeerGateways.hpp:
../vendor/link/include/ableton/discovery/AsioTypes.hpp:
../vendor/link/include/ableton/platforms/asio/AsioWrapper.hpp:
../vendor/link/modules/asio-standalone/include/asio.hpp:
../vendor/link/modules/asio-standalone/include/asio/any_completion_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/config.hpp:
../vendor/link/modules/asio-standalone/include/asio/version.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/allocator.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/type_traits.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/invocable_archetype.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/push_options.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/pop_options.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/equality_comparable.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/execute_member.hpp:
../vendor/link/modules/asio-standalone/include/asio/is_applicable_property.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/query_static_constexpr_member.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/static_query.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/any_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/assert.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/atomic_count.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/cstddef.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/executor_function.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/handler_alloc_helpers.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/memory.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/cstdint.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/throw_exception.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/recycling_allocator.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/thread_context.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/call_stack.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/noncopyable.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/tss_ptr.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/keyword_tss_ptr.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/thread_context.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/thread_info_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/multiple_exceptions.hpp:
../vendor/link/modules/asio-standalone/include/asio/associated_allocator.hpp:
../vendor/link/modules/asio-standalone/include/asio/associator.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/functional.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/non_const_lvalue.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/scoped_ptr.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/bad_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/blocking.hpp:
../vendor/link/modules/asio-standalone/include/asio/prefer.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/prefer_free.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/prefer_member.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/require_free.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/require_member.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/static_require.hpp:
../vendor/link/modules/asio-standalone/include/asio/query.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/query_member.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/query_free.hpp:
../vendor/link/modules/asio-standalone/include/asio/require.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/blocking_adaptation.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/event.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/posix_event.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/posix_event.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/throw_error.hpp:
../vendor/link/modules/asio-standalone/include/asio/error_code.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/error_code.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/local_free_on_block_exit.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/socket_types.hpp:
../vendor/link/modules/asio-standalone/include/asio/error.hpp:
../vendor/link/modules/asio-standalone/include/asio/system_error.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/error.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/throw_error.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/mutex.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/posix_mutex.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/scoped_lock.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/posix_mutex.ipp:
../vendor/link/modules/asio-standalone/include/asio/execution/context.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/context_as.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/inline_exception_handling.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/mapping.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/occupancy.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/outstanding_work.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/prefer_only.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution/relationship.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/any_completion_executor.ipp:
../vendor/link/modules/asio-standalone/include/asio/any_completion_handler.hpp:
../vendor/link/modules/asio-standalone/include/asio/any_io_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/execution_context.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/execution_context.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/handler_type_requirements.hpp:
../vendor/link/modules/asio-standalone/include/asio/async_result.hpp:
../vendor/link/modules/asio-standalone/include/asio/default_completion_token.hpp:
../vendor/link/modules/asio-standalone/include/asio/deferred.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/utility.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/deferred.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/service_registry.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/service_registry.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/service_registry.ipp:
../vendor/link/modules/asio-standalone/include/asio/impl/execution_context.ipp:
../vendor/link/modules/asio-standalone/include/asio/impl/any_io_executor.ipp:
../vendor/link/modules/asio-standalone/include/asio/associated_cancellation_slot.hpp:
../vendor/link/modules/asio-standalone/include/asio/cancellation_signal.hpp:
../vendor/link/modules/asio-standalone/include/asio/cancellation_type.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/cancellation_signal.ipp:
../vendor/link/modules/asio-standalone/include/asio/associated_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/inline_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/is_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/is_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/associated_immediate_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/cancellation_state.hpp:
../vendor/link/modules/asio-standalone/include/asio/recycling_allocator.hpp:
../vendor/link/modules/asio-standalone/include/asio/append.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/append.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/handler_cont_helpers.hpp:
../vendor/link/modules/asio-standalone/include/asio/handler_continuation_hook.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/initiation_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/as_tuple.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/as_tuple.hpp:
../vendor/link/modules/asio-standalone/include/asio/awaitable.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_datagram_socket.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_socket.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/io_object_impl.hpp:
../vendor/link/modules/asio-standalone/include/asio/io_context.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/chrono.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/concurrency_hint.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/wrapped_handler.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/bind_handler.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/initiate_dispatch.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/work_dispatcher.hpp:
../vendor/link/modules/asio-standalone/include/asio/executor_work_guard.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/scheduler.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/conditionally_enabled_event.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/conditionally_enabled_mutex.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/null_event.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/null_event.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/op_queue.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/scheduler_operation.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/handler_tracking.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/handler_tracking.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/scheduler_task.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/thread.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/posix_thread.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/posix_thread.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/scheduler.ipp:
../vendor/link/modules/asio-standalone/include/asio/config.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/config.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/config.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/limits.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/scheduler_thread_info.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/signal_blocker.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/posix_signal_blocker.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactor.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/kqueue_reactor.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/object_pool.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactor_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/operation.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/select_interrupter.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/pipe_select_interrupter.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/pipe_select_interrupter.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/slim_mutex.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/timer_queue_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/timer_queue_set.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/timer_queue_set.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/wait_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/kqueue_reactor.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/kqueue_reactor.ipp:
../vendor/link/modules/asio-standalone/include/asio/impl/io_context.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/completion_handler.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/fenced_block.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/std_fenced_block.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/handler_work.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/executor_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/io_context.ipp:
../vendor/link/modules/asio-standalone/include/asio/post.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/initiate_post.hpp:
../vendor/link/modules/asio-standalone/include/asio/socket_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/io_control.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/socket_option.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/buffer.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/array_fwd.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/string_view.hpp:
../vendor/link/modules/asio-standalone/include/asio/is_contiguous_iterator.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/is_buffer_sequence.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/buffer_sequence_adapter.hpp:
../vendor/link/modules/asio-standalone/include/asio/registered_buffer.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/buffer_sequence_adapter.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_null_buffers_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_accept_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/socket_holder.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/socket_ops.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/socket_ops.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_connect_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_recvfrom_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_sendto_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_service_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_recv_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_recvmsg_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_socket_send_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_wait_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/reactive_socket_service_base.ipp:
../vendor/link/modules/asio-standalone/include/asio/basic_file.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_io_object.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_random_access_file.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_raw_socket.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_readable_pipe.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/reactive_descriptor_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/descriptor_ops.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/descriptor_ops.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/descriptor_read_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/dispatch.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/descriptor_write_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/posix/descriptor_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/reactive_descriptor_service.ipp:
../vendor/link/modules/asio-standalone/include/asio/basic_seq_packet_socket.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_serial_port.hpp:
../vendor/link/modules/asio-standalone/include/asio/serial_port_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/serial_port_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/serial_port_base.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/posix_serial_port_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/posix_serial_port_service.ipp:
../vendor/link/modules/asio-standalone/include/asio/basic_signal_set.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/signal_set_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/signal_set_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/signal_handler.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/signal_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/signal_set_service.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/static_mutex.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/posix_static_mutex.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_socket_acceptor.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_socket_iostream.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_socket_streambuf.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_stream_socket.hpp:
../vendor/link/modules/asio-standalone/include/asio/steady_timer.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_waitable_timer.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/chrono_time_traits.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/deadline_timer_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/timer_queue.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/date_time_fwd.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/timer_scheduler.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/timer_scheduler_fwd.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/wait_handler.hpp:
../vendor/link/modules/asio-standalone/include/asio/wait_traits.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_stream_file.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_streambuf.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_streambuf_fwd.hpp:
../vendor/link/modules/asio-standalone/include/asio/basic_writable_pipe.hpp:
../vendor/link/modules/asio-standalone/include/asio/bind_allocator.hpp:
../vendor/link/modules/asio-standalone/include/asio/bind_cancellation_slot.hpp:
../vendor/link/modules/asio-standalone/include/asio/bind_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/uses_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/bind_immediate_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/buffer_registration.hpp:
../vendor/link/modules/asio-standalone/include/asio/buffered_read_stream_fwd.hpp:
../vendor/link/modules/asio-standalone/include/asio/buffered_read_stream.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/buffer_resize_guard.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/buffered_stream_storage.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/buffered_read_stream.hpp:
../vendor/link/modules/asio-standalone/include/asio/buffered_stream_fwd.hpp:
../vendor/link/modules/asio-standalone/include/asio/buffered_stream.hpp:
../vendor/link/modules/asio-standalone/include/asio/buffered_write_stream.hpp:
../vendor/link/modules/asio-standalone/include/asio/buffered_write_stream_fwd.hpp:
../vendor/link/modules/asio-standalone/include/asio/completion_condition.hpp:
../vendor/link/modules/asio-standalone/include/asio/write.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/write.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/base_from_cancellation_state.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/base_from_completion_cond.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/consuming_buffers.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/dependent_type.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/buffered_write_stream.hpp:
../vendor/link/modules/asio-standalone/include/asio/buffers_iterator.hpp:
../vendor/link/modules/asio-standalone/include/asio/cancel_after.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/cancel_after.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/timed_cancel_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/completion_payload.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/completion_message.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/completion_payload_handler.hpp:
../vendor/link/modules/asio-standalone/include/asio/cancel_at.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/cancel_at.hpp:
../vendor/link/modules/asio-standalone/include/asio/co_composed.hpp:
../vendor/link/modules/asio-standalone/include/asio/co_spawn.hpp:
../vendor/link/modules/asio-standalone/include/asio/compose.hpp:
../vendor/link/modules/asio-standalone/include/asio/composed.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/composed_work.hpp:
../vendor/link/modules/asio-standalone/include/asio/system_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/system_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/global.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/posix_global.hpp:
../vendor/link/modules/asio-standalone/include/asio/system_context.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/thread_group.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/system_context.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/system_context.ipp:
../vendor/link/modules/asio-standalone/include/asio/connect.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/connect.hpp:
../vendor/link/modules/asio-standalone/include/asio/connect_pipe.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/connect_pipe.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/connect_pipe.ipp:
../vendor/link/modules/asio-standalone/include/asio/consign.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/consign.hpp:
../vendor/link/modules/asio-standalone/include/asio/coroutine.hpp:
../vendor/link/modules/asio-standalone/include/asio/defer.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/initiate_defer.hpp:
../vendor/link/modules/asio-standalone/include/asio/detached.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/detached.hpp:
../vendor/link/modules/asio-standalone/include/asio/disposition.hpp:
../vendor/link/modules/asio-standalone/include/asio/executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/file_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/generic/basic_endpoint.hpp:
../vendor/link/modules/asio-standalone/include/asio/generic/detail/endpoint.hpp:
../vendor/link/modules/asio-standalone/include/asio/generic/detail/impl/endpoint.ipp:
../vendor/link/modules/asio-standalone/include/asio/generic/datagram_protocol.hpp:
../vendor/link/modules/asio-standalone/include/asio/generic/raw_protocol.hpp:
../vendor/link/modules/asio-standalone/include/asio/generic/seq_packet_protocol.hpp:
../vendor/link/modules/asio-standalone/include/asio/generic/stream_protocol.hpp:
../vendor/link/modules/asio-standalone/include/asio/high_resolution_timer.hpp:
../vendor/link/modules/asio-standalone/include/asio/immediate.hpp:
../vendor/link/modules/asio-standalone/include/asio/inline_or_executor.hpp:
../vendor/link/modules/asio-standalone/include/asio/io_context_strand.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/strand_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/strand_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/strand_service.ipp:
../vendor/link/modules/asio-standalone/include/asio/ip/address.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/address_v4.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/array.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/winsock_init.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/address_v4.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/address_v4.ipp:
../vendor/link/modules/asio-standalone/include/asio/ip/address_v6.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/address_v6.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/address_v6.ipp:
../vendor/link/modules/asio-standalone/include/asio/ip/bad_address_cast.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/address.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/address.ipp:
../vendor/link/modules/asio-standalone/include/asio/ip/address_v4_iterator.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/address_v4_range.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/address_v6_iterator.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/address_v6_range.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/network_v4.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/network_v4.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/network_v4.ipp:
../vendor/link/modules/asio-standalone/include/asio/ip/network_v6.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/network_v6.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/network_v6.ipp:
../vendor/link/modules/asio-standalone/include/asio/ip/basic_endpoint.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/detail/endpoint.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/detail/impl/endpoint.ipp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/basic_endpoint.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver_iterator.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver_entry.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver_query.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/resolver_query_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/resolver_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/basic_resolver_results.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/resolver_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/resolve_endpoint_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/resolve_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/resolve_query_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/resolver_service_base.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/resolver_thread_pool.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/resolver_thread_pool.ipp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/resolver_service_base.ipp:
../vendor/link/modules/asio-standalone/include/asio/ip/host_name.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/impl/host_name.ipp:
../vendor/link/modules/asio-standalone/include/asio/ip/icmp.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/multicast.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/detail/socket_option.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/tcp.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/udp.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/unicast.hpp:
../vendor/link/modules/asio-standalone/include/asio/ip/v6_only.hpp:
../vendor/link/modules/asio-standalone/include/asio/is_read_buffered.hpp:
../vendor/link/modules/asio-standalone/include/asio/is_write_buffered.hpp:
../vendor/link/modules/asio-standalone/include/asio/local/basic_endpoint.hpp:
../vendor/link/modules/asio-standalone/include/asio/local/detail/endpoint.hpp:
../vendor/link/modules/asio-standalone/include/asio/local/detail/impl/endpoint.ipp:
../vendor/link/modules/asio-standalone/include/asio/local/connect_pair.hpp:
../vendor/link/modules/asio-standalone/include/asio/local/datagram_protocol.hpp:
../vendor/link/modules/asio-standalone/include/asio/local/seq_packet_protocol.hpp:
../vendor/link/modules/asio-standalone/include/asio/local/stream_protocol.hpp:
../vendor/link/modules/asio-standalone/include/asio/packaged_task.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/future.hpp:
../vendor/link/modules/asio-standalone/include/asio/placeholders.hpp:
../vendor/link/modules/asio-standalone/include/asio/posix/basic_descriptor.hpp:
../vendor/link/modules/asio-standalone/include/asio/posix/basic_stream_descriptor.hpp:
../vendor/link/modules/asio-standalone/include/asio/posix/descriptor.hpp:
../vendor/link/modules/asio-standalone/include/asio/posix/stream_descriptor.hpp:
../vendor/link/modules/asio-standalone/include/asio/prepend.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/prepend.hpp:
../vendor/link/modules/asio-standalone/include/asio/random_access_file.hpp:
../vendor/link/modules/asio-standalone/include/asio/read.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/read.hpp:
../vendor/link/modules/asio-standalone/include/asio/read_at.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/read_at.hpp:
../vendor/link/modules/asio-standalone/include/asio/read_until.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/regex_fwd.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/read_until.hpp:
../vendor/link/modules/asio-standalone/include/asio/readable_pipe.hpp:
../vendor/link/modules/asio-standalone/include/asio/redirect_disposition.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/redirect_disposition.hpp:
../vendor/link/modules/asio-standalone/include/asio/redirect_error.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/redirect_error.hpp:
../vendor/link/modules/asio-standalone/include/asio/require_concept.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/require_concept_member.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/require_concept_free.hpp:
../vendor/link/modules/asio-standalone/include/asio/traits/static_require_concept.hpp:
../vendor/link/modules/asio-standalone/include/asio/serial_port.hpp:
../vendor/link/modules/asio-standalone/include/asio/signal_set.hpp:
../vendor/link/modules/asio-standalone/include/asio/static_thread_pool.hpp:
../vendor/link/modules/asio-standalone/include/asio/thread_pool.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/thread_pool.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/blocking_executor_op.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/thread_pool.ipp:
../vendor/link/modules/asio-standalone/include/asio/strand.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/strand_executor_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/strand_executor_service.hpp:
../vendor/link/modules/asio-standalone/include/asio/detail/impl/strand_executor_service.ipp:
../vendor/link/modules/asio-standalone/include/asio/stream_file.hpp:
../vendor/link/modules/asio-standalone/include/asio/streambuf.hpp:
../vendor/link/modules/asio-standalone/include/asio/system_timer.hpp:
../vendor/link/modules/asio-standalone/include/asio/this_coro.hpp:
../vendor/link/modules/asio-standalone/include/asio/thread.hpp:
../vendor/link/modules/asio-standalone/include/asio/use_awaitable.hpp:
../vendor/link/modules/asio-standalone/include/asio/use_future.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/use_future.hpp:
../vendor/link/modules/asio-standalone/include/asio/windows/basic_object_handle.hpp:
../vendor/link/modules/asio-standalone/include/asio/windows/basic_overlapped_handle.hpp:
../vendor/link/modules/asio-standalone/include/asio/windows/basic_random_access_handle.hpp:
../vendor/link/modules/asio-standalone/include/asio/windows/basic_stream_handle.hpp:
../vendor/link/modules/asio-standalone/include/asio/windows/object_handle.hpp:
../vendor/link/modules/asio-standalone/include/asio/windows/overlapped_handle.hpp:
../vendor/link/modules/asio-standalone/include/asio/windows/overlapped_ptr.hpp:
../vendor/link/modules/asio-standalone/include/asio/windows/random_access_handle.hpp:
../vendor/link/modules/asio-standalone/include/asio/windows/stream_handle.hpp:
../vendor/link/modules/asio-standalone/include/asio/writable_pipe.hpp:
../vendor/link/modules/asio-standalone/include/asio/write_at.hpp:
../vendor/link/modules/asio-standalone/include/asio/impl/write_at.hpp:
../vendor/link/include/ableton/discovery/InterfaceScanner.hpp:
../vendor/link/include/ableton/util/Injected.hpp:
../vendor/link/include/ableton/link/ClientSessionTimelines.hpp:
../vendor/link/include/ableton/link/GhostXForm.hpp:
../vendor/link/include/ableton/link/Timeline.hpp:
../vendor/link/include/ableton/discovery/NetworkByteStreamSerializable.hpp:
../vendor/link/include/ableton/platforms/darwin/Darwin.hpp:
../vendor/link/include/ableton/link/Beats.hpp:
../vendor/link/include/ableton/link/Tempo.hpp:
../vendor/link/include/ableton/link/Gateway.hpp:
../vendor/link/include/ableton/discovery/PeerGateway.hpp:
../vendor/link/include/ableton/discovery/UdpMessenger.hpp:
../vendor/link/include/ableton/discovery/IpInterface.hpp:
../vendor/link/include/ableton/discovery/MessageTypes.hpp:
../vendor/link/include/ableton/discovery/v1/Messages.hpp:
../vendor/link/include/ableton/discovery/Payload.hpp:
../vendor/link/include/ableton/util/SafeAsyncHandler.hpp:
../vendor/link/include/ableton/link/MeasurementService.hpp:
../vendor/link/include/ableton/link/LinearRegression.hpp:
../vendor/link/include/ableton/link/Measurement.hpp:
../vendor/link/include/ableton/link/PayloadEntries.hpp:
../vendor/link/include/ableton/link/PeerState.hpp:
../vendor/link/include/ableton/link/EndpointV4.hpp:
../vendor/link/include/ableton/link/EndpointV6.hpp:
../vendor/link/include/ableton/link/NodeState.hpp:
../vendor/link/include/ableton/link/ArrangementTimeline.hpp:
../vendor/link/include/ableton/link/NodeId.hpp:
../vendor/link/include/ableton/link/SessionId.hpp:
../vendor/link/include/ableton/link/StartStopState.hpp:
../vendor/link/include/ableton/link/v1/Messages.hpp:
../vendor/link/include/ableton/link/Median.hpp:
../vendor/link/include/ableton/link/PingResponder.hpp:
../vendor/link/include/ableton/link/Peers.hpp:
../vendor/link/include/ableton/link/SessionState.hpp:
../vendor/link/include/ableton/util/TripleBuffer.hpp:
../vendor/link/include/ableton/link/Sessions.hpp:
../vendor/link/include/ableton/link/SessionController.hpp:
../vendor/link/include/ableton/util/Log.hpp:
../vendor/link/include/ableton/platforms/asio/Context.hpp:
../vendor/link/include/ableton/platforms/asio/AsioTimer.hpp:
../vendor/link/include/ableton/platforms/asio/LockFreeCallbackDispatcher.hpp:
../vendor/link/include/ableton/platforms/asio/Socket.hpp:
../vendor/link/include/ableton/platforms/darwin/Clock.hpp:
../vendor/link/include/ableton/platforms/darwin/ThreadFactory.hpp:
../vendor/link/include/ableton/platforms/posix/ScanIpIfAddrs.hpp:
../vendor/link/include/ableton/platforms/stl/Random.hpp:
../vendor/link/include/ableton/Link.ipp:
../vendor/link/include/ableton/link/Phase.hpp:
../vendor/rtmidi/RtMidi.h:
