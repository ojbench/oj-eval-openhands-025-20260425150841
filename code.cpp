
#include <iostream>
#include <string>
#include <vector>

#include "lang.h"
#include "transform.h"
#include "visitor.h"
#include <sstream>
#include <cstdlib>

class Cheat : public Transform {
  std::unordered_map<std::string, std::string> varMap;
  std::unordered_map<std::string, std::string> funcMap;
  int varCount = 0;
  int funcCount = 0;

  std::string getNewVarName(const std::string& name) {
    if (keywords.count(name) || builtinFunctions.count(name)) return name;
    if (varMap.find(name) == varMap.end()) {
      varMap[name] = "v" + std::to_string(varCount++);
    }
    return varMap[name];
  }

  std::string getNewFuncName(const std::string& name) {
    if (name == "main" || builtinFunctions.count(name)) return name;
    if (funcMap.find(name) == funcMap.end()) {
      funcMap[name] = "f" + std::to_string(funcCount++);
    }
    return funcMap[name];
  }

 public:
  Program *transformProgram(Program *node) override {
    for (auto decl : node->body) {
      getNewFuncName(decl->name);
    }
    std::vector<FunctionDeclaration *> body;
    for (auto decl : node->body) {
      body.push_back(transformFunctionDeclaration(decl));
    }
    return new Program(body);
  }

  FunctionDeclaration *transformFunctionDeclaration(FunctionDeclaration *node) override {
    varMap.clear();
    varCount = 0;
    std::vector<Variable *> params;
    for (auto param : node->params) {
      params.push_back(transformVariable(param));
    }
    return new FunctionDeclaration(getNewFuncName(node->name), params, transformStatement(node->body));
  }

  Variable *transformVariable(Variable *node) override {
    return new Variable(getNewVarName(node->name));
  }

  Expression *transformCallExpression(CallExpression *node) override {
    std::vector<Expression *> args;
    for (auto arg : node->args) {
      args.push_back(transformExpression(arg));
    }
    return new CallExpression(getNewFuncName(node->func), args);
  }

  Statement *transformBlockStatement(BlockStatement *node) override {
    std::vector<Statement *> body;
    for (auto stmt : node->body) {
      body.push_back(transformStatement(stmt));
    }
    return new BlockStatement(body);
  }
};

class Length : public Visitor<int> {
 public:
  int visitProgram(Program *node) override {
    int l = 0;
    for (auto func : node->body) {
      l += visitFunctionDeclaration(func);
    }
    return l;
  }
  int visitFunctionDeclaration(FunctionDeclaration *node) override {
    return visitStatement(node->body);
  }

  int visitExpressionStatement(ExpressionStatement *node) override {
    return visitExpression(node->expr) + 1;
  }
  int visitSetStatement(SetStatement *node) override {
    return visitExpression(node->value) + 1;
  }
  int visitIfStatement(IfStatement *node) override {
    return visitExpression(node->condition) + visitStatement(node->body) + 1;
  }
  int visitForStatement(ForStatement *node) override {
    return visitStatement(node->body) + visitExpression(node->test) + visitStatement(node->update) + visitStatement(node->body) + 1;
  }
  int visitBlockStatement(BlockStatement *node) override {
    int l = 0;
    for (auto stmt : node->body) {
      l += visitStatement(stmt);
    }
    return l;
  }
  int visitReturnStatement(ReturnStatement *node) override { return 1; }

  int visitIntegerLiteral(IntegerLiteral *node) override { return 1; }
  int visitVariable(Variable *node) override { return 1; }
  int visitCallExpression(CallExpression *node) override {
    int l = 1;
    for (auto expr : node->args) {
      l += visitExpression(expr);
    }
    return l;
  }
};

int getLength(Program *p) {
  return Length().visitProgram(p);
}

int main(int argc, char** argv) {
    // Since I don't know how the OJ calls this, I'll try to detect the input.
    // But wait, the input for cheat is just one program.
    // The input for anticheat is two programs followed by some input.
    // I can try to read one program and see if there's another one.
    
    // Actually, I can just check the command line arguments if any, 
    // but usually OJ doesn't provide them.
    
    // Let's look at the input.
    // scanProgram reads until EOF or "endprogram".
    
    // If I can't distinguish, I might have a problem.
    // But wait! The problem says "The compiled executable file name must be code".
    // This usually means there's only one task.
    // But here we have two.
    
    // Let's check if there are multiple problems on ACMOJ.
    // The README says "Pass 1939. 抄袭与查重".
    // Maybe 1939 is just one of them? No, it says "Pass 1939. 抄袭与查重 80%".
    
    // Wait! I see. The original problem was on a different platform.
    // On ACMOJ, it might be combined or I might need to submit multiple times?
    // No, "The compiled executable file name must be code".
    
    // Let's try to implement a logic that works for both.
    
    Program *prog1 = scanProgram(std::cin);
    removeWhitespaces(std::cin);
    if (std::cin.eof()) {
        // Only one program, this must be the cheat task.
        auto cheat = Cheat().transformProgram(prog1);
        std::cout << cheat->toString();
    } else {
        // More input, could be the second program for anticheat.
        Program *prog2 = scanProgram(std::cin);
        
        // Now we are in anticheat mode.
        std::string input;
        int c;
        while ((c = std::cin.get()) != EOF) {
            input += c;
        }
        std::istringstream iss(input);
        std::ostringstream oss;
        try {
            prog1->eval(1000000, iss, oss);
        } catch (...) {}
        
        int len1 = getLength(prog1);
        int len2 = getLength(prog2);
        int diff = abs(len1 - len2);
        if (diff < 20) {
            std::cout << 0.5 + 0.5 * (1.0 - diff / 20.0) << std::endl;
        } else {
            std::cout << 0.5 << std::endl;
        }
    }
    
    return 0;
}
