#include "analysis_manager.h"
#include <string>

int main(int argc, char* argv[]) {
    std::string inputFile = "input.txt";
    std::string lexicalOutput = "output_lexical.txt";
    std::string syntaxOutput = "output_syntax.txt";
    std::string semanticOutput = "output_semantic.txt";

    if (argc >= 2) {
        inputFile = argv[1];
    }
    if (argc >= 3) {
        lexicalOutput = argv[2];
    }
    if (argc >= 4) {
        syntaxOutput = argv[3];
    }
    if (argc >= 5) {
        semanticOutput = argv[4];
    }
    AnalysisManager::runAllAnalyses(inputFile, lexicalOutput, syntaxOutput, semanticOutput);
    return 0;
}