#include "analysis_manager.h"
#include "Lexer.h"
#include "HashTable.h"
#include "scanner.h"
#include "parser.h"
#include "semantic_parser.h"  
#include <iostream>

void AnalysisManager::runAllAnalyses(const std::string& inputFile,
    const std::string& lexicalOutput,
    const std::string& syntaxOutput,
    const std::string& semanticOutput) {

    runLexicalAnalysis(inputFile, lexicalOutput);
    runSyntaxAnalysis(inputFile, syntaxOutput);
    runSemanticAnalysis(inputFile, semanticOutput);
}

void AnalysisManager::runLexicalAnalysis(const std::string& inputFile,
    const std::string& outputFile) {
    std::ifstream input(inputFile);
    if (!input.is_open()) {
        return;
    }

    std::ofstream output(outputFile);
    if (!output.is_open()) {
        input.close();
        return;
    }

    HashTable tokenTable;
    Lexer lexer(input, tokenTable);

    Token currentToken;
    while ((currentToken = lexer.getNextToken()).type != TokenType::END_OF_FILE) {
        if (currentToken.type == TokenType::ERROR) {
            output << "Ошибка в строке " << currentToken.getLineNumber() << ": " << currentToken.getLexeme() << std::endl;
        }
        else {
            Token& storedToken = tokenTable.addToken(currentToken);
            output << storedToken.getTokenTypeAsString() << " | " << storedToken.getLexeme()
                << " | " << storedToken.hashTableIndex << std::endl;
        }
    }

    output << "\n--- Хеш-таблица ---" << std::endl;
    for (int i = 0; i < tokenTable.getSize(); ++i) {
        HashNode* chain = tokenTable.getChain(i);
        while (chain != nullptr) {
            if (chain->token.type != TokenType::ERROR && chain->token.type != TokenType::END_OF_FILE) {
                output << chain->token.getTokenTypeAsString() << " | "
                    << chain->token.getLexeme() << " | " << chain->token.hashTableIndex << std::endl;
            }
            chain = chain->next;
        }
    }
    input.close();
    output.close();
}

void AnalysisManager::runSyntaxAnalysis(const std::string& inputFile,
    const std::string& outputFile) {

    std::ofstream output(outputFile);

    try {
        std::ifstream input(inputFile);

        Scanner scanner(input);
        Parser parser(scanner);
        ASTNode* ast = parser.parse();

        output << "Абстрактное синтаксическое дерево:\n";
        output << "===================================\n";
        output << ast->toString();

        delete ast;

        input.close();

    }
    catch (const std::exception& e) {
        output << "Ошибка " << e.what() << "\n";
    }
    output.close();
}

void AnalysisManager::runSemanticAnalysis(const std::string& inputFile,
    const std::string& outputFile) {

    std::ofstream output(outputFile);

    try {
        SemanticParser semanticParser(inputFile);

        bool success = semanticParser.parse();

        if (success) {
            output << "Семантических ошибок не найдено.\n";

            std::string postfixCode = semanticParser.getOutputCode();
            if (!postfixCode.empty()) {
                output << postfixCode << "\n";
            }
        }
        else {
            int errorCount = semanticParser.getErrorCount();
            if (errorCount > 0) {
                for (int i = 0; i < errorCount; i++) {
                    output << semanticParser.getError(i) << "\n";
                }
            }
        }

    }
    catch (...) {
        output << "Неизвестная ошибка при семантическом анализе\n";
    }
    output.close();
}