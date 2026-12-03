# ctest: `<tool> health --extensions cpp h` and `-e cpp h` read both values, and an extension no language has exits 2 with one sentence listing the ones it reads.
#   cmake -DTESTED_EXECUTABLE=<program> -DREPOSITORY=<dir> -P CheckExtensionsOption.cmake

execute_process(
        COMMAND "${TESTED_EXECUTABLE}" health --extensions cpp h --top 1 --dir "${REPOSITORY}"
        OUTPUT_QUIET
        ERROR_VARIABLE twoExtensionsError
        RESULT_VARIABLE twoExtensionsExitCode)

if (NOT twoExtensionsExitCode EQUAL 0)
    message(FATAL_ERROR "`health --extensions cpp h` exited ${twoExtensionsExitCode}: ${twoExtensionsError}")
endif ()

execute_process(
        COMMAND "${TESTED_EXECUTABLE}" health -e cpp h --top 1 --dir "${REPOSITORY}"
        OUTPUT_QUIET
        ERROR_VARIABLE shortFormError
        RESULT_VARIABLE shortFormExitCode)

if (NOT shortFormExitCode EQUAL 0)
    message(FATAL_ERROR "`health -e cpp h` exited ${shortFormExitCode}: ${shortFormError}")
endif ()

execute_process(
        COMMAND "${TESTED_EXECUTABLE}" diff -e cpp rs
        OUTPUT_QUIET
        ERROR_VARIABLE shortFormUnknownError
        RESULT_VARIABLE shortFormUnknownExitCode)

if (NOT shortFormUnknownExitCode EQUAL 2 OR NOT shortFormUnknownError MATCHES "^codehealth diff: -e must be one of ")
    message(FATAL_ERROR "`diff -e cpp rs` exited ${shortFormUnknownExitCode} and printed: ${shortFormUnknownError}")
endif ()

execute_process(
        COMMAND "${TESTED_EXECUTABLE}" diff --extensions cpp rs
        OUTPUT_QUIET
        ERROR_VARIABLE unknownExtensionError
        RESULT_VARIABLE unknownExtensionExitCode)

set(expectedError "codehealth diff: --extensions must be one of .c, .cc, .cjs, .cpp, .cts, .cxx, .h, .hh, .hpp, .hxx, .inl, .ipp, .js, .jsx, .m, .mjs, .mm, .mts, .py, .pyi, .tpp, .ts, .tsx, not 'rs'\n")
string(REPLACE "\r\n" "\n" unknownExtensionError "${unknownExtensionError}")

if (NOT unknownExtensionExitCode EQUAL 2)
    message(FATAL_ERROR "`diff --extensions cpp rs` exited ${unknownExtensionExitCode}, not 2")
endif ()

if (NOT unknownExtensionError STREQUAL expectedError)
    message(FATAL_ERROR "`diff --extensions cpp rs` printed:\n${unknownExtensionError}\ninstead of:\n${expectedError}")
endif ()
