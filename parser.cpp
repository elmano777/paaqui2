#include <iostream>
#include <stdexcept>
#include "token.h"
#include "scanner.h"
#include "ast.h"
#include "parser.h"

using namespace std;

// =============================
// Métodos de la clase Parser
// =============================

Parser::Parser(Scanner* sc) : scanner(sc) {
    previous = nullptr;
    current = scanner->nextToken();
    if (current->type == Token::ERR) {
        throw runtime_error("Error léxico");
    }
}

bool Parser::match(Token::Type ttype) {
    if (check(ttype)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::check(Token::Type ttype) {
    if (isAtEnd()) return false;
    return current->type == ttype;
}

bool Parser::advance() {
    if (!isAtEnd()) {
        Token* temp = current;
        if (previous) delete previous;
        current = scanner->nextToken();
        previous = temp;

        if (check(Token::ERR)) {
            throw runtime_error("Error lexico");
        }
        return true;
    }
    return false;
}

bool Parser::isAtEnd() {
    return (current->type == Token::END);
}


// =============================
// Reglas gramaticales
// =============================

Programa* Parser::parseProgram() {
    Programa* ast = parseP();
    if (!isAtEnd()) {
        throw runtime_error("Error sintáctico");
    }
    cout << "Parseo exitoso" << endl;
    return ast;
}

Programa* Parser::parseP() {
    Programa* p =  new Programa();
    while (!isAtEnd()) {
        p->slist.push_back(parsestmt());
        match(Token::SEMICOL);
    }
    return p;
}

Stmt *Parser::parsestmt() {
    Exp* e;
    if(match(Token::IF)){
        match(Token::LPAREN);
        e = parseREXP();
        match(Token::RPAREN);
        list<Stmt*> thenList = parseBlock();
        list<Stmt*> elseList;
        if(match(Token::ELSE)){
            elseList = parseBlock();
        }
        return new IfStmt(e,thenList,elseList);
    }
    else if(match(Token::WHILE)){
        match(Token::LPAREN);
        e = parseREXP();
        match(Token::RPAREN);
        list<Stmt*> body = parseBlock();
        return new WhileStmt(e,body);
    }
    else if (match(Token::PRINT)) {
        match(Token::LPAREN);
        e = parseCEXP();
        match(Token::RPAREN);
        return new PrintStmt(e);
    }
    else if (match(Token::ID)) {
        string texto = previous->text;
        match(Token::ASSIGN);
        e = parseCEXP();
        return new AsignStmt(texto,e);
    }
    else {
        throw runtime_error("Error sintáctico");
    }
}

list<Stmt*> Parser::parseBlock(){
    list<Stmt*> stmts;
    match(Token::LBRACE);
    while(!check(Token::RBRACE) && !isAtEnd()){
        stmts.push_back(parsestmt());
        match(Token::SEMICOL);
    }
    match(Token::RBRACE);
    return stmts;
}

Exp* Parser::parseREXP(){
    Exp* l = parseCEXP();
    while ( match(Token::LT) || match(Token::GT) || match(Token::EQ))
    {
       BinaryOp op;
       if(previous->type == Token::LT) op = LT_OP;
       else if(previous->type == Token::GT) op = GT_OP;
       else op = EQ_OP;
       Exp* r =parseCEXP();
       l= new BinaryExp(l,r,op); 
    }
    return l;
    
}

Exp* Parser::parseCEXP() {
    Exp* l = parseE();
    while (match(Token::PLUS) || match(Token::MINUS)) {
        BinaryOp op;
        if (previous->type == Token::PLUS){
            op = PLUS_OP;
        }
        else{
            op = MINUS_OP;
        }
        Exp* r = parseE();
        l = new BinaryExp(l, r, op);
    }
    return l;
}



Exp* Parser::parseE() {
    Exp* l = parseT();
    while (match(Token::MUL) || match(Token::DIV)) {
        BinaryOp op;
        if (previous->type == Token::MUL){
            op = MUL_OP;
        }
        else{
            op = DIV_OP;
        }
        Exp* r = parseT();
        l = new BinaryExp(l, r, op);
    }
    return l;
}


Exp* Parser::parseT() {
    Exp* l = parseF();
    if (match(Token::POW)) {
        BinaryOp op = POW_OP;
        Exp* r = parseF();
        l = new BinaryExp(l, r, op);
    }
    return l;
}

Exp* Parser::parseF() {
    Exp* e; 
    if (match(Token::NUM)) {
        return new NumberExp(stoi(previous->text));
    }
    else if (match(Token::ID)) {
        return new IdExp(previous->text);
    }
    else if (match(Token::LPAREN))
    {
        e = parseCEXP();
        match(Token::RPAREN);
        return e;
    }
    else if (match(Token::SQRT))
    {   
        match(Token::LPAREN);
        e = parseCEXP();
        match(Token::RPAREN);
        return new SqrtExp(e);
    }
    else {
        throw runtime_error("Error sintáctico");
    }
}
