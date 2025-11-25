#pragma once

#include "AST.h"
#include "Lexer.h"
#include "llvm/Support/raw_ostream.h"

class Parser {
        Lexer& Lex;
        Token Tok;
        bool HasError;

    public:
        Parser(Lexer& Lex) : Lex(Lex), HasError(false) {
            advance();
        }
        void error() {
            llvm::errs() << "Unexpected token: " << Tok.getText() << "\n";
            HasError = true;
        }

        void advance() {
            Lex.next(Tok);
        }

        bool expect(Token::TokenKind Token) {
            if (Tok.getKind() != Token) {
                error();
                return true;
            }
            return false;
        }

        bool consume(Token::TokenKind Token) {
            if (expect(Token)) {
                return true;
            }
            advance();
            return false;
        }

        bool hasError() { return HasError; }

        AST *parseCalc();
        Expr *parseExpr();
        Expr *parseTerm();
        Expr *parseFactor();

        AST* parse();
};