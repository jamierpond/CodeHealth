#include "FixtureRepository.h"

#include <History.h>
#include <Repository.h>

#include <NanoTest/NanoTest.h>

using namespace nano;
using namespace CodeHealth;

namespace
{
constexpr auto fixtureCommitTime = 1700000000LL;
}

auto tExcludes =
    test("Repository/excludes build, vendored and generated directories") = []
{
    check(isExcludedPath("node_modules/x/index.js"));
    check(isExcludedPath("web/build/App.js"));
    check(isExcludedPath("build-release/gen.cpp"));
    check(isExcludedPath("cmake-build-debug/a.cpp"));
    check(isExcludedPath("Lib/ThirdParty/miniz/miniz.c"));
    check(isExcludedPath("src/Generated/Api.ts"));
    check(isExcludedPath("src/types.d.ts"));
    check(!isExcludedPath("Lib/eacp/Core/App.cpp"));
    check(!isExcludedPath("src/BuildSettings.cpp"));
};

auto tSubfolder = test("Repository/a folder inside a repository measures only "
                       "that folder's files, with their contents") = []
{
    auto repository = CodeHealth::Testing::FixtureRepository {};
    repository.writeWorkingFile("library/Inside.cpp", "int inside() { return 1; }\n");
    repository.writeWorkingFile("Outside.cpp", "int outside() { return 2; }\n");
    repository.stageWorkingTree();
    repository.commit("Fixture", fixtureCommitTime);

    auto measurement =
        measureRepository({.repository = repository.getPath() / "library"});

    check(measurement.files.size() == 1);
    check(measurement.files.front().path == "library/Inside.cpp");
    check(measurement.files.front().functions.size() == 1);
};
