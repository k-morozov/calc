#include "Sema.h"

#include "llvm/ADT/StringSet.h"
#include "llvm/Support/raw_ostream.h"
#include <llvm-20/llvm/ADT/StringRef.h>

namespace {
class DeclCheck : public ASTVisitor {
    llvm::StringSet<> Scope;
    bool HasError;

    enum ErrorType { Twice, Not};

    void Error(ErrorType ET, llvm::StringRef V) {
        llvm::errs() << "Variable " << V << " "
            << (ET == ErrorType::Twice ? "yet" : "not") << " declareted\n";
        HasError = true;
    }

public:
    DeclCheck() : HasError(false) {}

    bool hasError() const {
        return HasError;
    }

    void visit(Factor &Node) override {
        if (Node.getKind() != Factor::ValueKind::Ident) {
            return;
        }
        if (!Scope.contains(Node.getVal())) {
            Error(ErrorType::Not, Node.getVal());
        }
    }
    void visit(BinaryOp &) override {}

    void visit(WithDecl &Node) override {
        for (auto I = Node.begin(), E = Node.end(); I != E; ++I) {
            if (!Scope.insert(*I).second) {
                Error(ErrorType::Twice, *I);
            }
        }

        if (Node.getExpr()) {
            Node.getExpr()->accept(*this);
        } else {
            HasError = true;
        }
    }
};
} // namespace

bool Sema::semantic(AST *Tree) {
    if (!Tree) {
        return false;
    }

    DeclCheck check;
    Tree->accept(check);

    return check.hasError();
};