#include "Lexer.h"
#include <llvm-20/llvm/ADT/StringRef.h>

namespace charinfo {
LLVM_READNONE inline bool isWhiteSpace(char c) {
    return c == ' ' || c == '\t' || c == '\f' ||
        c == '\v' ||
        c == '\r' || c == '\n';
};

LLVM_READNONE inline bool isDigit(char c) {
    return c >= '0' && c <= '9';
}
LLVM_READNONE inline bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z');
}
} // namespace charinfo


void Lexer::next(Token& token) {
    while (*BufferPtr && charinfo::isWhiteSpace(*BufferPtr)) {
        BufferPtr++;
    }

    if (!*BufferPtr) {
        token.Kind = Token::EOI;
        return;
    }

    if (charinfo::isLetter(*BufferPtr)) {
        const char * end = BufferPtr + 1;
        while (charinfo::isLetter(*end)) {
            end++;
        }
        llvm::StringRef Name(BufferPtr, end - BufferPtr);
        Token::TokenKind Kind =  Name == "with" ? Token::KW_WITH : Token::IDENT;
        formToken(token, end, Kind);
        return;
    }

     if (charinfo::isDigit(*BufferPtr)) {
        const char * end = BufferPtr + 1;
        while (charinfo::isDigit(*end)) {
            end++;   
        }
        formToken(token, end, Token::NUMBER);
        return;
    }

    switch (*BufferPtr) {
        #define CASE(ch, tok) \
        case ch: formToken(token, BufferPtr + 1, tok); break
        CASE('+', Token::PLUS);
        CASE('-', Token::MINUS);
        CASE('*', Token::STAR);
        CASE('/', Token::SLASH);
        CASE(':', Token::Token::COLON);
        CASE(',', Token::Token::COMMA);
        CASE('(', Token::Token::L_PAREN);
        CASE(')', Token::Token::R_PAREN);
        #undef CASE
        default:
            formToken(token, BufferPtr + 1, Token::UNKNOWN);
    }

    return;
}

void Lexer::formToken(Token &Result, const char *TokEnd, Token::TokenKind Kind) {
    Result.Kind = Kind;
    Result.Text = llvm::StringRef(BufferPtr, TokEnd - BufferPtr);
    BufferPtr = TokEnd;
}