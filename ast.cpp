#include "ast.h"
#include "visitor.h"
#include <iostream>

using namespace std;

// ------------------ Exp ------------------
Exp::~Exp() {}

string Exp::binopToChar(BinaryOp op) {
    switch (op) {
        case PLUS_OP:  return "+";
        case MINUS_OP: return "-";
        case MUL_OP:   return "*";
        case DIV_OP:   return "/";
        case POW_OP:   return "**";
        case LT_OP:    return "<";
        case GT_OP:    return ">";
        case EQ_OP:    return "==";
        default:       return "?";
    }
}

// ------------------ BinaryExp ------------------
BinaryExp::BinaryExp(Exp* l, Exp* r, BinaryOp o)
    : left(l), right(r), op(o) {}

    
BinaryExp::~BinaryExp() {
    delete left;
    delete right;
}



// ------------------ NumberExp ------------------
NumberExp::NumberExp(int v) : value(v) {}

NumberExp::~NumberExp() {}


// ------------------ SqrtExp ------------------
SqrtExp::SqrtExp(Exp* v) : value(v) {}

SqrtExp::~SqrtExp() {}

//
Programa::Programa() {}

void IfStmt::accept(Visitor* visitor){
    visitor->visit(this);
}

IfStmt::IfStmt(Exp* c, list<Stmt*> t, list<Stmt*> e) : condition(c), thenList(t), elseList(e){}
IfStmt::~IfStmt(){
    delete condition;
    for(auto s: thenList) delete s;
    for(auto s: elseList) delete s;
}

void WhileStmt::accept(Visitor* visitor){
    visitor->visit(this);
}

WhileStmt::WhileStmt(Exp* c, list<Stmt*> b) : condition(c), body(b){}
WhileStmt::~WhileStmt(){
    delete condition;
    for(auto s: body) delete s;
}


Programa::~Programa(){}

Stmt::~Stmt(){}

PrintStmt::PrintStmt(Exp* e) {
    exp=e;
}

PrintStmt::~PrintStmt() {

}

AsignStmt::AsignStmt(string texto, Exp * e) {
    variable=  texto;
    exp = e;
}

AsignStmt::~AsignStmt() {

}

// ------------------ NumberExp ------------------
IdExp::IdExp(string v) : value(v) {}

IdExp::~IdExp() {}
