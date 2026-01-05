#ifndef ANALYSIS_MANAGER_H
#define ANALYSIS_MANAGER_H

#include <string>

class AnalysisManager {
public:
    static void runAllAnalyses(const std::string& inputFile,
        const std::string& lexicalOutput,
        const std::string& syntaxOutput,
        const std::string& semanticOutput);

    static void runSemanticAnalysis(const std::string& inputFile,
        const std::string& outputFile);  

private:
    static void runLexicalAnalysis(const std::string& inputFile,
        const std::string& outputFile);

    static void runSyntaxAnalysis(const std::string& inputFile,
        const std::string& outputFile);
};

#endif