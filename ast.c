#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ast.h"

// Создание атома
Reg create_atom_reg(const char* value) {
    Reg reg;
    reg.type = ATOM_C;
    strncpy(reg.value.atom, value, ATOM_LEN - 1);
    reg.value.atom[ATOM_LEN - 1] = '\0';
    return reg;
}

Reg build_string_node(const char* value) {
    return create_atom_reg(value);
}

// Создание CONS-ячейки
ConsCell* create_cons_cell(Reg car, Reg cdr) {
    ConsCell* cell = (ConsCell*)malloc(sizeof(ConsCell));
    cell->car = car;
    cell->cdr = cdr;
    return cell;
}

Reg create_cons_reg(Reg car, Reg cdr) {
    Reg reg;
    reg.type = CONS_C;
    reg.value.cons = create_cons_cell(car, cdr);
    return reg;
}

// Создание пустого списка (NIL)
Reg create_nil() {
    return create_atom_reg("NIL");
}

// Проверка на NIL
int is_nil(Reg node) {
    return node.type == ATOM_C && strcmp(node.value.atom, "NIL") == 0;
}

// Построение узлов AST
Reg build_int_node(const char* value) {
    return create_atom_reg(value);
}

Reg build_id_node(const char* value) {
    return create_atom_reg(value);
}

Reg build_quote_node(Reg expr) {
    // QUOTE expr представляется как (QUOTE . (expr . NIL))
    Reg quoted_expr = create_cons_reg(expr, create_nil());
    return create_cons_reg(create_atom_reg("QUOTE"), quoted_expr);
}

Reg build_car_node(Reg list) {
    return create_cons_reg(create_atom_reg("CAR"), 
                          create_cons_reg(list, create_nil()));
}

Reg build_cdr_node(Reg list) {
    return create_cons_reg(create_atom_reg("CDR"), 
                          create_cons_reg(list, create_nil()));
}

Reg build_cons_node(Reg car, Reg cdr) {
    return create_cons_reg(create_atom_reg("CONS"), 
                          create_cons_reg(car, 
                          create_cons_reg(cdr, create_nil())));
}

Reg build_atom_node(Reg expr) {
    return create_cons_reg(create_atom_reg("ATOM"), 
                          create_cons_reg(expr, create_nil()));
}

Reg build_equal_node(Reg left, Reg right) {
    return create_cons_reg(create_atom_reg("EQUAL"), 
                          create_cons_reg(left, 
                          create_cons_reg(right, create_nil())));
}

Reg build_math_node(const char* op, Reg left, Reg right) {
    return create_cons_reg(create_atom_reg(op), 
                          create_cons_reg(left, 
                          create_cons_reg(right, create_nil())));
}

Reg build_cond_node(Reg condition, Reg then_expr, Reg else_expr) {
    // COND представляется как (CONS condition (CONS then_expr (CONS else_expr NIL)))
    Reg else_part = create_cons_reg(else_expr, create_nil());
    Reg then_part = create_cons_reg(then_expr, else_part);
    Reg cond_part = create_cons_reg(condition, then_part);
    return create_cons_reg(create_atom_reg("COND"), cond_part);
}

Reg build_lambda_node(Reg params, Reg body) {
    return create_cons_reg(create_atom_reg("LAMBDA"), 
                          create_cons_reg(params, 
                          create_cons_reg(body, create_nil())));
}

Reg build_let_node(Reg bindings, Reg body) {
    return create_cons_reg(create_atom_reg("LET"), 
                          create_cons_reg(bindings, 
                          create_cons_reg(body, create_nil())));
}

Reg build_application_node(Reg function, Reg args) {
    // Применение функции: (function . args)
    return create_cons_reg(function, args);
}

// Печать AST
void print_ast(Reg node, int depth) {
    for (int i = 0; i < depth; i++) printf("  ");
    
    if (node.type == ATOM_C) {
        printf("ATOM: %s\n", node.value.atom);
    } else {
        printf("CONS:\n");
        print_ast(node.value.cons->car, depth + 1);
        print_ast(node.value.cons->cdr, depth + 1);
    }
}

// Рекурсивное освобождение памяти
void free_ast(Reg node) {
    if (node.type == CONS_C) {
        free_ast(node.value.cons->car);
        free_ast(node.value.cons->cdr);
        free(node.value.cons);
    }
    // Для атомов не нужно освобождать память, так как они хранятся в стеке
}