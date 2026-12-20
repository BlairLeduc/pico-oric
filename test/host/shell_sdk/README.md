# Stand-ins for the SDK, for `picocalc_shell.h`

Declarations only, so that `test_shellargs` can compile the shell's header
on the host. It uses the header's arguments, which touch no hardware; nothing
here is defined, as nothing calls the parts that would need it.
