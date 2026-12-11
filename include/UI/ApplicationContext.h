#ifndef ADL_APPLICATIONCONTEXT_H
#define ADL_APPLICATIONCONTEXT_H

#include <filesystem>
#include <optional>
#include <string>
#include <vector>
#include "Common/IntermediateModel.h"

struct ApplicationContext {
    // std::optional<std::filesystem::path> selectedFile;
    // std::vector<std::string> errors;

    bool processingComplete = false;

    // std::unique_ptr<Simulator> simulator;
    IntermediateModel model;
};
#endif //ADL_APPLICATIONCONTEXT_H