#pragma once

#include "llvm/ADT/StringRef.h"

class Lexer;

class Token {
    friend Lexer;

    public:
        enum TokenKind : unsigned int {
            EOI,
            UNKNOWN,
            IDENT,
            NUMBER,
            COMMA,
            COLON,
            PLUS,
            MINUS,
            STAR,
            SLASH,
            L_PAREN,
            R_PAREN,
            KW_WITH,
        };

    private:
        TokenKind Kind;
        llvm::StringRef Text;

    public:
        TokenKind getKind() const { return Kind; }
        llvm::StringRef getText() const { return Text; }

        bool is(TokenKind K) const { return Kind == K; }
        bool isOneOf(TokenKind K1, TokenKind K2) const {
            return is(K1) || is(K2);
        }

        template<typename ...Ts>
        bool isOneOf(TokenKind K1, TokenKind K2, Ts... Ks) const {
            return is(K1) || isOneOf(K2, Ks...);
        }
};

class Lexer {
    const char* BufferStart;
    const char* BufferPtr;

    public:
        Lexer(const llvm::StringRef &Buffer) {
            BufferStart = Buffer.begin();
            BufferPtr = BufferStart;
        }

        void next(Token&);

    private:
        void formToken(Token &Result, const char *TokEnd, Token::TokenKind Kind);
};