if (NOT TARGET NanoTest)
    lockstep_add_package(
            NAME NanoTest
            GITHUB_REPOSITORY eyalamirmusic/NanoTest
            GIT_TAG main
            SYSTEM YES)
endif ()

add_executable(CodeHealthTests
        MetricsTests.cpp
        TypeScriptMetricsTests.cpp
        ScoreTests.cpp
        RepositoryTests.cpp
        LargeSourceTests.cpp
        CouplingTests.cpp
        ParallelTests.cpp
        GitRecordsTests.cpp
        DiffTests.cpp
        DuplicationTests.cpp
        DuplicateViewTests.cpp
        CommandNamesTests.cpp
        CohesionTests.cpp
        PythonMetricsTests.cpp
        PythonRulesTests.cpp
        GitHubReportTests.cpp)
target_link_libraries(CodeHealthTests PRIVATE NanoTest NanoTestMain CodeHealthCore)
target_compile_definitions(CodeHealthTests PRIVATE CODEHEALTH_REPOSITORY_DIR="${PROJECT_SOURCE_DIR}")
nano_discover_tests(CodeHealthTests)

pond_add_version_test(codehealth codehealth)

add_test(NAME codehealthPrintsItsAgentDocs
        COMMAND "${CMAKE_COMMAND}"
                "-DTESTED_EXECUTABLE=$<TARGET_FILE:codehealth>"
                "-DTOOL_NAME=codehealth"
                "-DAGENT_DOCS=${PROJECT_SOURCE_DIR}/docs/AgentDocs.md"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/CheckAgentDocs.cmake")

add_test(NAME codehealthExtensionsOption
        COMMAND "${CMAKE_COMMAND}"
                "-DTESTED_EXECUTABLE=$<TARGET_FILE:codehealth>"
                "-DREPOSITORY=${PROJECT_SOURCE_DIR}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/CheckExtensionsOption.cmake")
