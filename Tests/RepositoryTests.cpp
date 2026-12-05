#include "FixtureRepository.h"

#include <History.h>
#include <Repository.h>

#include <NanoTest/NanoTest.h>

#include <algorithm>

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

<<<<<<< Updated upstream
auto tSubfolder = test("Repository/a folder inside a repository measures only "
                       "that folder's files, with their contents") = []
{
    auto repository = CodeHealth::Testing::FixtureRepository {};
    repository.writeWorkingFile("library/Inside.cpp",
                                "int inside() { return 1; }\n");
    repository.writeWorkingFile("Outside.cpp", "int outside() { return 2; }\n");
    repository.stageWorkingTree();
    repository.commit("Fixture", fixtureCommitTime);

    auto measurement =
        measureRepository({.repository = repository.getPath() / "library"});

    check(measurement.files.size() == 1);
    check(measurement.files.front().path == "library/Inside.cpp");
    check(measurement.files.front().functions.size() == 1);
};

auto tAnalysedPathExtensions =
    test("Repository/a wanted extension matches with or without its dot, in any "
         "case") = []
{
    check(isAnalysedPath("src/App.cpp", {}));
    check(isAnalysedPath("src/App.cpp", {"CPP"}));
    check(isAnalysedPath("src/App.cpp", {".h", ".cpp"}));
    check(!isAnalysedPath("src/App.ts", {"cpp", "h"}));
    check(!isAnalysedPath("build/App.cpp", {"cpp"}));
};

auto tExtensionsMeasured =
    test("Repository/limited to one extension, only files with it are measured") = []
{
    auto repository = CodeHealth::Testing::FixtureRepository {};
    repository.writeWorkingFile("App.cpp", "int app() { return 1; }\n");
    repository.writeWorkingFile("App.h", "int app();\n");
    repository.writeWorkingFile("Page.ts", "export const page = () => 2;\n");
    repository.writeWorkingFile("tool.py", "def tool():\n    return 3\n");
    repository.stageWorkingTree();
    repository.commit("Fixture", fixtureCommitTime);

    auto measurement = measureRepository(
        {.repository = repository.getPath(), .extensions = {".ts"}});

    check(measurement.files.size() == 1);
    check(measurement.files.front().path == "Page.ts");
=======
namespace
{
constexpr auto firstCommitTime = 1700000000LL;
constexpr auto secondsBetweenCommits = 60LL;
constexpr auto changesTogetherCount = 12;

std::string makeNumberedFunction(const std::string& name, int number)
{
    return "int " + name + "(int a)\n{\n    if (a > 0)\n        return a + "
           + std::to_string(number) + ";\n    return 0;\n}\n";
}

// Two folders whose files each change together, so each folder has its own
// hotspots and its own coupled pair.
Testing::FixtureRepository makeRepositoryWithTwoFolders()
{
    auto repository = Testing::FixtureRepository {};

    for (auto change = 0; change <= changesTogetherCount; ++change)
    {
        repository.stageFile("lib/First.cpp", makeNumberedFunction("first", change));
        repository.stageFile("lib/Second.cpp",
                             makeNumberedFunction("second", change));
        repository.stageFile("app/Other.cpp", makeNumberedFunction("other", change));
        repository.stageFile("app/Another.cpp",
                             makeNumberedFunction("another", change));
        repository.commit("Fixture",
                          firstCommitTime + change * secondsBetweenCommits);
    }

    repository.checkOutHead();
    return repository;
}

const Testing::FixtureRepository& getRepositoryWithTwoFolders()
{
    static const auto repository = makeRepositoryWithTwoFolders();
    return repository;
}

bool isUnderLibraryFolder(const std::string& path)
{
    return path.starts_with("lib/");
}
} // namespace

auto tScopeOfFolder =
    test("Repository/a folder resolves to its work tree root and path prefix") = []
{
    auto& repository = getRepositoryWithTwoFolders();
    auto atRoot = resolveRepositoryScope(repository.getPath());
    auto inFolder = resolveRepositoryScope(repository.getPath() / "lib");

    check(atRoot.pathPrefix.empty());
    check(inFolder.pathPrefix == "lib/");
    check(eacp::Files::isSameFile(inFolder.workTreeRoot, repository.getPath()));
};

auto tAnalysesOnlyTheFolder =
    test("Repository/analysing a folder reports only its files, measured") = []
{
    auto& repository = getRepositoryWithTwoFolders();
    auto options = AnalysisOptions {
        .repository = resolveRepositoryScope(repository.getPath() / "lib")};
    auto analysis = analyseRepository(options, getDefaultScoringRules());

    check(analysis.files.size() == 2);
    check(std::ranges::all_of(
        analysis.files, isUnderLibraryFolder, &FileHealth::path));
    check(std::ranges::all_of(
        analysis.files,
        [](auto& file) { return file.linesOfCode > 1 && file.functionCount == 1; }));
};

auto tHistoryOnlyOfTheFolder =
    test("Repository/hotspots and coupling of a folder ignore other folders") = []
{
    auto& repository = getRepositoryWithTwoFolders();
    auto options = AnalysisOptions {
        .repository = resolveRepositoryScope(repository.getPath() / "lib")};
    auto analysis = analyseRepository(options, getDefaultScoringRules());

    check(analysis.hotspots.size() == 2);
    check(std::ranges::all_of(
        analysis.hotspots, isUnderLibraryFolder, &Hotspot::path));
    check(analysis.hotspots.front().commitCount == changesTogetherCount);
    check(analysis.couplings.size() == 1);
    check(isUnderLibraryFolder(analysis.couplings.front().firstPath));
    check(isUnderLibraryFolder(analysis.couplings.front().secondPath));

    for (auto& commit: readCommits(options.repository, "HEAD", {}))
        check(std::ranges::all_of(commit.paths, isUnderLibraryFolder));
};

auto tScopeOutsideRepository =
    test("Repository/a folder outside any git work tree is an error") = []
{
    auto outside = eacp::TemporaryFile {};
    eacp::Files::createDirectories(outside.path());
    auto message = std::string {};

    try
    {
        resolveRepositoryScope(outside.path());
    }
    catch (const std::exception& error)
    {
        message = error.what();
    }

    check(message.find(outside.path().str()) != std::string::npos);
>>>>>>> Stashed changes
};
