#include "Sema.h"

#include "llvm/ADT/StringMap.h"
#include "llvm/Support/raw_ostream.h"
#include <llvm-20/llvm/ADT/StringRef.h>

namespace {
class DeclCheck : public ASTVisitor {
    llvm::StringMap<size_t> Scope;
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
        } else {
            Scope[Node.getVal()]++;
        }
    }

    void visit(BinaryOp &Node) override {
        if (auto *node = Node.getLeft()) {
            node->accept(*this);
        } else {
            HasError = true;
        }

        if (auto *node = Node.getRight()) {
            node->accept(*this);
        } else {
            HasError = true;
        }
    }

    void visit(WithDecl &Node) override {
        for (auto I = Node.begin(), E = Node.end(); I != E; ++I) {
            if (!Scope.insert(std::make_pair(*I, 0)).second) {
                Error(ErrorType::Twice, *I);
            }
        }

        if (Node.getExpr()) {
            Node.getExpr()->accept(*this);
        } else {
            HasError = true;
        }

        for (const auto& [V, c] : Scope) {
            if (0 == c) {
                llvm::outs() << "Variable " << V << " is not used.\n";
            }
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