#pragma once

enum NodeType {
	NT_START,
    NT_S_SQ,
    NT_S_ID,
    NT_QUOTE,
    NT_CAR,
    NT_CDR,
    NT_CONS,
    NT_ATOM,
    NT_EQUAL,
    NT_ADD,
    NT_SUB,
    NT_MUL,
    NT_DIVE,
    NT_REM,
    NT_LEQ,
    NT_COND,
    NT_LAMBDA,
    NT_LET,
    NT_LETREC,
    NT_CALL,
    NT_CALL_ARGS_NODE,
    NT_CALL_ARGS_END,
    NT_CONST_STRING,
    NT_CONST_NUMBER,
    NT_CONST_LIST,
    NT_CONST_LIST_NODE, 
    NT_CONST_LIST_END,
    NT_PARAMS_NODE,
    NT_PARAMS_END,
    NT_PAIRS_NODE,
    NT_PAIRS_END,
    NT_PAIR
};



void readEnvironment();

void compileAndWriteResult(void* expr, const char* fileName);