#include "Parser.h"
#include "AST.h"
#include "Lexer.h"
#include <llvm-20/llvm/ADT/SmallVector.h>
#include <llvm-20/llvm/ADT/StringRef.h>

AST *Parser::parse() {
    AST *Res = Parser::parseCalc();
    expect(Token::EOI);
    return Res;
};

// calc : ("with" ident ("," ident)* ":")? expr ;
AST *Parser::parseCalc() {
    Expr *E;
    llvm::SmallVector<llvm::StringRef, 8> Vars;
    if (Tok.is(Token::KW_WITH)) {
        advance();
    }
    
    if (expect(Token::IDENT)) {
        goto _error;
    }

    Vars.push_back(Tok.getText());
    advance();

    while (Tok.is(Token::COMMA)) {
        advance();
        if (expect(Token::IDENT)) {
            goto _error;
        }
        Vars.push_back(Tok.getText());
        advance();
    }

    if (consume(Token::COLON)) {
        goto _error;
    }

    E = parseExpr();

    return new WithDecl(Vars, E);

    _error:
      return nullptr;
}


Expr *Parser::parseExpr() {
  Expr *Left = parseTerm();
  while (Tok.isOneOf(Token::PLUS, Token::MINUS)) {
    BinaryOp::Operator Op = Tok.getKind() == Token::PLUS ? BinaryOp::Plus : BinaryOp::Minus;

    advance();
    Expr *Right = parseTerm();
    Left = new BinaryOp(Op, Left, Right);
  }
  return Left;
}

Expr *Parser::parseTerm() {
  Expr *Left = parseFactor();
  while (Tok.isOneOf(Token::STAR, Token::SLASH)) {
    BinaryOp::Operator Op = Tok.getKind() == Token::STAR ? BinaryOp::Multi : BinaryOp::Div;

    advance();
    Expr *Right = parseTerm();
    Left = new BinaryOp(Op, Left, Right);
  }
  return Left;
}

Expr *Parser::parseFactor() {
  Expr *Res = nullptr;
  switch (Tok.getKind()) {
    case Token::NUMBER:
      Res = new Factor(Factor::Number, Tok.getText());
      advance(); break;
    case Token::IDENT:
      Res = new Factor(Factor::Ident, Tok.getText());
      advance(); break;
    // case Token::L_PAREN:
    //   advance();
    //   Res = parseExpr();
    //   if (!consume(Token::R_PAREN)) break;
    default:
      if (!Res)
        error();
      while (!Tok.isOneOf(Token::R_PAREN, Token::STAR,
                          Token::PLUS, Token::MINUS,
                          Token::SLASH, Token::EOI))
        advance();
  }
  return Res;
}