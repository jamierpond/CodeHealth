#pragma once

#include "Coupling.h"
#include "History.h"
#include "Score.h"

#include <eacp/Core/Utils/Containers.h>
#include <eacp/Core/Utils/FilePath.h>

namespace CodeHealth
{
struct Hotspot
{
    std::string path;
    int commitCount = 0;
    int totalComplexity = 0;
    double healthScore = 10.0;
    long long hotspotScore = 0;

    MIRO_REFLECT(path, commitCount, totalComplexity, healthScore, hotspotScore)
};

struct AnalysisOptions
{
    RepositoryScope repository;
    std::string ref = "HEAD";
    std::string since;
    int jobCount = 1;
    // Empty analyses every extension codehealth reads.
    eacp::Vector<std::string> extensions;
};

struct Analysis
{
    std::string repository;
    std::string pathPrefix;
    std::string revision;
    std::string since;
    std::vector<FileHealth> files;
    std::vector<Hotspot> hotspots;
    std::vector<Coupling> couplings;
    std::vector<FunctionClone> functionClones;

    MIRO_REFLECT(repository,
                 pathPrefix,
                 revision,
                 since,
                 files,
                 hotspots,
                 couplings,
                 functionClones)
};

bool isExcludedPath(std::string_view path);

bool isAnalysedPath(std::string_view path,
                    const eacp::Vector<std::string>& wantedExtensions);

std::vector<std::string> readFilesAtRef(const eacp::FilePath& repository,
                                        const std::string& ref,
                                        const std::vector<std::string>& paths);

struct RepositoryMeasurement
{
    std::vector<FileMetrics> files;
    std::vector<FunctionClone> functionClones;
};

RepositoryMeasurement measureRepository(const AnalysisOptions& options);

// Largest first; equal sizes by path then line of A, then of B.
std::vector<FunctionClone> keepLargestClones(std::vector<FunctionClone> clones);

// The duplicated pairs the summary lists, in its order.
std::vector<FunctionClone>
    findReportedFunctionClones(const AnalysisOptions& options);

std::vector<FileHealth> assessFiles(const std::vector<FileMetrics>& metrics,
                                    const ScoringRules& rules);

Analysis analyseRepository(const AnalysisOptions& options,
                           const ScoringRules& rules);
} // namespace CodeHealth
