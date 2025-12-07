#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <map>
#include <regex>
extern "C" {
#include "compiler.h"
#include "yacc.tab.h"
}
#pragma warning(disable:4996)

using namespace std;

enum class Type {
	NUMBER, BOOL, STRING, LIST, FUNCTION, NIL, UNDEFINED
};

vector<vector<string>> ctx = { { "A", "Y" } };

pair<int, int> getSymbol(string name) {
	for (int i = 0; i < ctx.size(); i++) {
		vector<string> frameSymbols = ctx[i];
		for (int j = 0; j < frameSymbols.size(); j++) {
			if (frameSymbols[j] == name) {
				return pair<int, int>(i, j);
			}
		}
		
	}
	throw runtime_error("Символ " + name + " не найден");
}

void setSymbol(string name) {
	if (ctx.size() == 0) {
		throw runtime_error("Контекст пуст");
	}
	for (int j = 0; j < ctx[0].size(); j++) {
		if (ctx[0][j] == name) {
			throw runtime_error("Символ уже есть в текущем кадре контекста");
		}
	}
	ctx[0].push_back(name);
}

void pushFrame() {
	ctx.insert(ctx.begin(), vector<string>());
}

void popFrame() {
	if (ctx.size() == 0) {
		throw runtime_error("Нет кадра в стеке контекста");
	}
	ctx.erase(ctx.begin());
}

string compile_S_ID(YYSTYPE* n) {
	pair<int, int> p = getSymbol(n->node.value); // ищет символ в окружении и возвращает идентификатор номера в подсписке
	return "LD ( " + to_string(p.first) + " " + to_string(p.second) + " )\n";
}

string compile_CONST_NUMBER(YYSTYPE* n) {
	return n->node.value;
}

string compile_CONST_STRING(YYSTYPE* n) {
	return n->node.value;
}

string compile_QUOTE(YYSTYPE* n);
string compile_S(YYSTYPE* n);

string compile_CONST_LIST(YYSTYPE* n) {
	YYSTYPE* child1 = (YYSTYPE*)n->node.children;
	if (n->node.typeCode == NT_CONST_LIST_END) {
		return "";
	}
	if (n->node.typeCode == NT_CONST_LIST_NODE) {
		YYSTYPE* child2 = ((YYSTYPE*)n->node.children) + 1;
		string result = compile_CONST_LIST(child1);
		result += " " + compile_QUOTE(child2);
		return result;
	}
	throw runtime_error("Ожидается тип узла CONST_LIST_END или CONST_LIST_NODE в compile_CONST_LIST");
}

string compile_QUOTE(YYSTYPE* n) {
	YYSTYPE* child = (YYSTYPE*)n->node.children;
	if (n->node.typeCode == NT_CONST_NUMBER) {
		return compile_CONST_NUMBER(child);
	}
	if (n->node.typeCode == NT_CONST_STRING) {
		return compile_CONST_STRING(child);
	}
	if (n->node.typeCode == NT_CONST_LIST) {
		return "(" + compile_CONST_LIST(child) + " )";
	}
	throw runtime_error("Ожидается тип узла CONST_NUMBER, CONST_STRING, CONST_LIST в compile_QUOTE");
}

string compile_CAR(YYSTYPE* n) {
	return compile_S(n) + "CAR\n";
}

string compile_CDR(YYSTYPE* n) {
	return compile_S(n) + "CDR\n";
}

string compile_ATOM(YYSTYPE* n) {
	return compile_S(n) + "ATOM\n";
}

string compile_CONS(YYSTYPE* n1, YYSTYPE* n2) {
	return compile_S(n2) + compile_S(n1) + "CONS\n";
}

string compile_EQUAL(YYSTYPE* n1, YYSTYPE* n2) {
	return compile_S(n1) + compile_S(n2) + "EQ\n";
}

string compile_ADD(YYSTYPE* n1, YYSTYPE* n2) {
	return compile_S(n1) + compile_S(n2) + "ADD\n";
}

string compile_SUB(YYSTYPE* n1, YYSTYPE* n2) {
	return compile_S(n1) + compile_S(n2) + "SUB\n";
}

string compile_MUL(YYSTYPE* n1, YYSTYPE* n2) {
	return compile_S(n1) + compile_S(n2) + "MUL\n";
}

string compile_DIVE(YYSTYPE* n1, YYSTYPE* n2) {
	return compile_S(n1) + compile_S(n2) + "DIVE\n";
}

string compile_REM(YYSTYPE* n1, YYSTYPE* n2) {
	return compile_S(n1) + compile_S(n2) + "REM\n";
}

string compile_LEQ(YYSTYPE* n1, YYSTYPE* n2) {
	return compile_S(n1) + compile_S(n2) + "LEQ\n";
}

vector<string> compile_PARAMS(YYSTYPE* n) {
	if (n->node.typeCode == NT_PARAMS_END) {
		return vector<string>();
	}
	if (n->node.typeCode == NT_PARAMS_NODE) {
		YYSTYPE* child1 = (YYSTYPE*)n->node.children;
		YYSTYPE* child2 = ((YYSTYPE*)n->node.children) + 1;
		vector<string> args = compile_PARAMS(child2);
		args.insert(args.begin(), child1->node.value);
		return args;
	}
	throw runtime_error("Ожидается тип узла PARAMS_END и PARAMS_NODE в compile_PARAMS");
}

string compile_LAMBDA(YYSTYPE* n1, YYSTYPE* n2) {
	vector<string> params = compile_PARAMS(n1); // выделит место для X и Y
	pushFrame();
	for (int i = 0; i < params.size(); i++) {
		setSymbol(params[i]); // поместит в стек X и Y [X,Y] [A Y]
	}
	string result = "LDF (\n" + compile_S(n2) + "RTN )\n";
	popFrame();
	return result;
}

pair<string, string> compile_PAIR(YYSTYPE* n) {
	YYSTYPE* child1 = (YYSTYPE*)n->node.children;
	YYSTYPE* child2 = ((YYSTYPE*)n->node.children) + 1;
	return pair<string, string>(child1->node.value, compile_S(child2));
}

vector<pair<string, string>> compile_PAIR_SQ(YYSTYPE* n) {
	if (n->node.typeCode == NT_PAIRS_END) {
		return vector<pair<string, string>>();
	}
	if (n->node.typeCode == NT_PAIRS_NODE) {
		YYSTYPE* child1 = (YYSTYPE*)n->node.children;
		YYSTYPE* child2 = ((YYSTYPE*)n->node.children) + 1;
		vector<pair<string, string>> params = compile_PAIR_SQ(child1);
		pair<string, string> pair = compile_PAIR(child2);
		params.push_back(pair);
		return params;
	}
	throw runtime_error("Ожидается тип узла PAIRS_END и PAIRS_NODE в compile_PAIR_SQ");
}

string compile_LET(YYSTYPE* n1, YYSTYPE* n2) {
	vector<pair<string, string>> params = compile_PAIR_SQ(n2);
	pushFrame();
	for (int i = 0; i < params.size(); i++) {
		setSymbol(params[i].first);
	}
	string result = "LDC NIL\n";
	for (int i = params.size() - 1; i >= 0; i--) {
		result += params[i].second + "CONS\n";
	}
	result += "LDF (\n";
	result += compile_S(n1);
	result += "RTN )\nAP\n";
	popFrame();
	return result;
}

pair<string, YYSTYPE*> parse_PAIR(YYSTYPE* n) {
	YYSTYPE* child1 = (YYSTYPE*)n->node.children;
	YYSTYPE* child2 = ((YYSTYPE*)n->node.children) + 1;
	return pair<string, YYSTYPE*>(child1->node.value, child2);
}

vector<pair<string, YYSTYPE*>> parse_PAIR_SQ(YYSTYPE* n) {
	if (n->node.typeCode == NT_PAIRS_END) {
		return vector<pair<string, YYSTYPE*>>();
	}
	if (n->node.typeCode == NT_PAIRS_NODE) {
		YYSTYPE* child1 = (YYSTYPE*)n->node.children;
		YYSTYPE* child2 = ((YYSTYPE*)n->node.children) + 1;
		vector<pair<string, YYSTYPE*>> params = parse_PAIR_SQ(child1);
		pair<string, YYSTYPE*> pair = parse_PAIR(child2);
		params.push_back(pair);
		return params;
	}
	throw runtime_error("Ожидается тип узла PAIRS_END и PAIRS_NODE в compile_PAIR_SQ");
}

string compile_LETREC(YYSTYPE* n1, YYSTYPE* n2) {
	vector<pair<string, YYSTYPE*>> params = parse_PAIR_SQ(n2);
	pushFrame();
	for (int i = 0; i < params.size(); i++) {
		setSymbol(params[i].first);
	}
	string result = "DUM LDC NIL\n";
	for (int i = params.size() - 1; i >= 0; i--) {
		result += compile_S(params[i].second) + "CONS\n";
	}
	result += "LDF (\n";
	result += compile_S(n1);
	result += "RTN )\nRAP\n";
	popFrame();
	return result;
}

vector<string> compile_CALL_ARGS(YYSTYPE* n) {
	if (n->node.typeCode == NT_CALL_ARGS_END) {
		return vector<string>();
	}
	if (n->node.typeCode == NT_CALL_ARGS_NODE) {
		YYSTYPE* child1 = (YYSTYPE*)n->node.children;
		YYSTYPE* child2 = ((YYSTYPE*)n->node.children) + 1;
		vector<string> args = compile_CALL_ARGS(child1);
		args.push_back(compile_S(child2));
		return args;
	}
	throw runtime_error("Ожидается тип узла CALL_ARGS_END и CALL_ARGS в compile_CALL_ARGS");
}

string compile_CALL(YYSTYPE* n1, YYSTYPE* n2) {
	string func = compile_S(n1);
	vector<string> args = compile_CALL_ARGS(n2);
	string result = "LDC NIL\n";
	for (int i = args.size() - 1; i >= 0; i--) {
		result += args[i] + "CONS\n";
	}
	result += func + "AP\n";
	return result;
}

string compile_COND(YYSTYPE* n1, YYSTYPE* n2, YYSTYPE* n3) {
	string o1 = compile_S(n1);
	string o2 = compile_S(n2);
	string o3 = compile_S(n3);
	return o1 + "SEL (\n" + o2 + "JOIN ) (\n" + o3 + "JOIN )\n";
}

string compile_S_SQ(YYSTYPE* n) {
	YYSTYPE* child1 = (YYSTYPE*)n->node.children;
	if (n->node.typeCode == NT_QUOTE) {
		return "LDC " + compile_QUOTE(child1) + "\n";
	}
	if (n->node.typeCode == NT_CAR) {
		return compile_CAR(child1);
	}
	if (n->node.typeCode == NT_CDR) {
		return compile_CDR(child1);
	}
	if (n->node.typeCode == NT_ATOM) {
		return compile_ATOM(child1);
	}
	YYSTYPE* child2 = ((YYSTYPE*)n->node.children) + 1;
	if (n->node.typeCode == NT_CONS) {
		return compile_CONS(child1, child2);
	}
	if (n->node.typeCode == NT_EQUAL) {
		return compile_EQUAL(child1, child2);
	}
	if (n->node.typeCode == NT_ADD) {
		return compile_ADD(child1, child2);
	}
	if (n->node.typeCode == NT_SUB) {
		return compile_SUB(child1, child2);
	}
	if (n->node.typeCode == NT_MUL) {
		return compile_MUL(child1, child2);
	}
	if (n->node.typeCode == NT_DIVE) {
		return compile_DIVE(child1, child2);
	}
	if (n->node.typeCode == NT_REM) {
		return compile_REM(child1, child2);
	}
	if (n->node.typeCode == NT_LEQ) {
		return compile_LEQ(child1, child2);
	}
	if (n->node.typeCode == NT_LAMBDA) {
		return compile_LAMBDA(child1, child2);
	}
	if (n->node.typeCode == NT_LET) {
		return compile_LET(child1, child2);
	}
	if (n->node.typeCode == NT_LETREC) {
		return compile_LETREC(child1, child2);
	}
	if (n->node.typeCode == NT_CALL) {
		return compile_CALL(child1, child2);
	}
	YYSTYPE* child3 = ((YYSTYPE*)n->node.children) + 2;
	if (n->node.typeCode == NT_COND) {
		return compile_COND(child1, child2, child3);
	}
	throw runtime_error("Ожидается тип узла QUOTE, CAR, CDR, ATOM, CONS, EQUAL, ADD, SUB, MUL, DIVE, REM, LEQ, LAMBDA, LET, LETREC, CALL, COND  в compile_S_SQ");
}

string compile_S(YYSTYPE* n) {
	YYSTYPE* child = (YYSTYPE*) n->node.children;
	if (n->node.typeCode == NT_S_ID) {
		return compile_S_ID(child);
	}
	else if (n->node.typeCode == NT_S_SQ) {
		return compile_S_SQ(child);
	}
	throw runtime_error("Ожидается тип узла S_ID и S_SQ в compile_S");
}

void compileAndWriteResult(void* expr, const char* fileName)
{
	setlocale(LC_ALL, "Rus");
	FILE* f = fopen(fileName, "w");
	YYSTYPE* n = (YYSTYPE*)expr;
	if (n->node.typeCode != NT_START) {
		cout << "Ошибка! Корневой узел дерева имеет неподходящий тип" << endl;
		return;
	}
	YYSTYPE* child = (YYSTYPE*)n->node.children;
	try {
		fprintf(f, "%s", (compile_S(child) + "STOP\n").c_str());
	}
	catch (runtime_error e) {
		cout << "Ошибка трансляции программы: " << e.what() << endl;
	}
}

