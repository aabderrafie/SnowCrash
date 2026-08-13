(module
  (import "wasi_snapshot_preview1" "proc_exit" (func $proc_exit (param i32)))
  (import "wasi_snapshot_preview1" "fd_write" (func $fd_write (param i32 i32 i32 i32) (result i32)))
  
  (memory (export "memory") 1)
  
  (func (export "_start")
    ;; Just exit cleanly
    (call $proc_exit (i32.const 0))
  )
)
  
