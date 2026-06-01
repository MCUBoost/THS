# Common compiler flags applied to all build types.
# -Wall: Enable all commonly used warning messages.
# -Wextra: Enable some extra (more rare) warning messages.
set(compiler_flags_common
    -Wall
    -Wextra
)

# Debug flags:
# -g: Generate debug information.
# -O0: No optimization, easier to debug.
# -fno-omit-frame-pointer: Keep the frame pointer for better debugging.
# -fno-optimize-sibling-calls: Help debugger backtrace through calls.
set(compiler_flags_debug
    -g
    -O0
    -fno-omit-frame-pointer
    -fno-optimize-sibling-calls
)

# Release flags:
# -O3: Highest optimization.
# -Wunused-parameter: Warn about unused parameters.
# -Wunused-variable: Warn about unused variables.
# -Wunused-function: Warn about unused functions.
# -Wunused-label: Warn about unused labels.
# -Wunused-value: Warn about unused values.
# -Wunused-type: Warn about unused types.
# -Werror: Treat warnings as errors.
set(compiler_flags_release
    -O3
    -Wunused-parameter
    -Wunused-variable
    -Wunused-function
    -Wunused-label
    -Wunused-value
    -Wunused-type
    -Werror
)

