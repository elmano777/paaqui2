#include <iostream>
#include <fstream>
#include <cmath>
#include "ast.h"
#include "visitor.h"


using namespace std;

///////////////////////////////////////////////////////////////////////////////////
int BinaryExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int NumberExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int IdExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int SqrtExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

void PrintStmt::accept(Visitor* visitor) {
    visitor->visit(this);
}

void AsignStmt::accept(Visitor* visitor) {
    visitor->visit(this);
}

void Programa::accept(Visitor* visitor) {
    visitor->visit(this);
}

///////////////////////////////////////////////////////////////////////////////////

int PrintVisitor::visit(BinaryExp* exp) {
    exp->left->accept(this);
    cout << ' ' << Exp::binopToChar(exp->op) << ' ';
    exp->right->accept(this);
    return 0;
}

int PrintVisitor::visit(NumberExp* exp) {
    cout << exp->value;
    return 0;
}

int PrintVisitor::visit(SqrtExp* exp) {
    cout << "sqrt(";
    exp->value->accept(this);
    cout <<  ")";
    return 0;
}


void PrintVisitor::imprimir(Programa* programa){
    if (programa)
    {
        cout << "Codigo:" << endl;
        programa->accept(this);
        cout << endl;
    }
    return ;
}

///////////////////////////////////////////////////////////////////////////////////
int EVALVisitor::visit(BinaryExp* exp) {
    int result;
    int v1 = exp->left->accept(this);
    int v2 = exp->right->accept(this);
    switch (exp->op) {
        case PLUS_OP:
            result = v1 + v2;
            break;
        case MINUS_OP:
            result = v1 - v2;
            break;
        case MUL_OP:
            result = v1 * v2;
            break;
        case DIV_OP:
            if (v2 != 0)
                result = v1 / v2;
            else {
                cout << "Error: división por cero" << endl;
                result = 0;
            }
            break;
        case POW_OP:
            result = pow(v1,v2);
            break;
        case LT_OP:
            result= (v1<v2) ? 1 : 0;
            break;
        case GT_OP:
            result= (v1>v2) ? 1 : 0;
            break;
        case EQ_OP:
            result= (v1==v2) ? 1 : 0;
            break;
        default:
            cout << "Operador desconocido" << endl;
            result = 0;
    }
    return result;
}

int EVALVisitor::visit(NumberExp* exp) {
    return exp->value;
}

int EVALVisitor::visit(SqrtExp* exp) {
    return floor(sqrt( exp->value->accept(this)));
}


void EVALVisitor::interprete(Programa* programa){
    if (programa)
    {
        cout << "Interprete:" <<endl;
        programa->accept(this);
        cout << endl;
    }
    return;
}

void EVALVisitor::visit(AsignStmt *stm) {
    memoria[stm->variable]=stm->exp->accept(this);
}

int EVALVisitor::visit(IdExp *e) {
    return memoria[e->value];
}


void EVALVisitor::visit(PrintStmt *stm) {
    cout << stm->exp->accept(this)<<endl;
}

void EVALVisitor::visit(Programa *p) {
    for (auto i:p->slist) {
        i->accept(this);
    }
}

void EVALVisitor::visit(IfStmt *stm) {
    if(stm->condition->accept(this)){
        for(auto i : stm->thenList) i->accept(this);
    } else{
        for(auto i: stm->elseList) i->accept(this);
    }
}

void EVALVisitor::visit(WhileStmt *stm) {
    while (stm->condition->accept(this)){
        for(auto i : stm->body) i->accept(this);
    }
}



void PrintVisitor::visit(AsignStmt *stm) {
    cout << stm->variable << " = ";
    stm->exp->accept(this);
    cout << endl;
}
void PrintVisitor::visit(PrintStmt *stm) {
    cout << "print (";
    stm->exp->accept(this);
    cout << ")"<< endl;
}

void PrintVisitor::visit(Programa * p) {
    for (auto i:p->slist) {
        i->accept(this);
    }
}

int PrintVisitor::visit(IdExp *e) {
    cout << e->value;
    return 0;
}

void PrintVisitor::visit(IfStmt *stm){
    cout<< "if (";
    stm->condition->accept(this);
    cout<<") {"<<endl;
    for(auto i : stm->thenList) i->accept(this);
    cout << "}";
    if(!stm->elseList.empty()){
        cout << "else {" <<endl;
        for(auto i: stm->elseList) i->accept(this);
        cout<<"}";
    }
    cout<<endl;
}

void PrintVisitor::visit(WhileStmt *stm){
    cout<< "while (";
    stm->condition->accept(this);
    cout<<") {"<<endl;
    for(auto i : stm->body) i->accept(this);
    cout<<"}" << endl;
}

// ======================= DOT VISITOR ======================= //

DotVisitor::DotVisitor() : nodeCounter(0), lastNodeId(-1) {}
DotVisitor::~DotVisitor() {}

int DotVisitor::newNode() {
    return nodeCounter++;
}

void DotVisitor::printNode(int id, string label) {
    outFile << "  node" << id << " [label=\"" << label << "\"];\n";
}

void DotVisitor::printEdge(int parent, int child, string label) {
    outFile << "  node" << parent << " -> node" << child;
    if (!label.empty()) outFile << " [label=\"" << label << "\"]";
    outFile << ";\n";
}

void DotVisitor::graficar(Programa* programa) {
    outFile.open("ast.dot");
    if (!outFile.is_open()) {
        cout << "Error: no se pudo abrir ast.dot para escribir." << endl;
        return;
    }
    outFile << "digraph AST {\n";
    if (programa) {
        programa->accept(this);
    }
    outFile << "}\n";
    outFile.close();
}

int DotVisitor::visit(BinaryExp* exp) {
    int id = newNode();
    printNode(id, Exp::binopToChar(exp->op));
    int leftId = exp->left->accept(this);
    printEdge(id, leftId);
    int rightId = exp->right->accept(this);
    printEdge(id, rightId);
    return id;
}

int DotVisitor::visit(NumberExp* exp) {
    int id = newNode();
    printNode(id, to_string(exp->value));
    return id;
}

int DotVisitor::visit(SqrtExp* exp) {
    int id = newNode();
    printNode(id, "sqrt");
    int valId = exp->value->accept(this);
    printEdge(id, valId);
    return id;
}

int DotVisitor::visit(IdExp* exp) {
    int id = newNode();
    printNode(id, exp->value);
    return id;
}

void DotVisitor::visit(AsignStmt* stm) {
    int id = newNode();
    printNode(id, "=");
    
    int leftId = newNode();
    printNode(leftId, stm->variable);
    printEdge(id, leftId);
    
    int rightId = stm->exp->accept(this);
    printEdge(id, rightId);
    
    lastNodeId = id;
}

void DotVisitor::visit(PrintStmt* stm) {
    int id = newNode();
    printNode(id, "print");
    int valId = stm->exp->accept(this);
    printEdge(id, valId);
    lastNodeId = id;
}

void DotVisitor::visit(IfStmt* stm) {
    int id = newNode();
    printNode(id, "if");

    int condId = stm->condition->accept(this);
    printEdge(id,condId,"cond");

    int thenId = newNode();
    printNode(thenId,"then");
    printEdge(id, thenId);
    for(auto i: stm->thenList){
        i->accept(this);
        printEdge(thenId,lastNodeId);
    }

    if(!stm->elseList.empty()){
        int elseId = newNode();
        printNode(elseId,"else");
        printEdge(id, elseId);
        for(auto i: stm->elseList){
            i->accept(this);
            printEdge(elseId,lastNodeId);
        }
    }
    lastNodeId = id;
}

void DotVisitor::visit(WhileStmt* stm) {
    int id = newNode();
    printNode(id, "while");

    int condId = stm->condition->accept(this);
    printEdge(id,condId,"cond");

    int bodyId = newNode();
    printNode(bodyId,"body");
    printEdge(id, bodyId);
    for(auto i: stm->body){
        i->accept(this);
        printEdge(bodyId,lastNodeId);
    }
    lastNodeId = id;
}

void DotVisitor::visit(Programa* program) {
    int id = newNode();
    printNode(id, "Programa");
    for (auto i : program->slist) {
        i->accept(this);
        printEdge(id, lastNodeId);
    }
    lastNodeId = id;
}