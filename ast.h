#ifndef AST_H
#define AST_H

#define ATOM_LEN 21  // 20 символов + '\0'

typedef enum { CONS_C, ATOM_C } Tag;

typedef struct ConsCell ConsCell;
typedef struct Reg Reg;

struct Reg {
    Tag type;
    union {
        ConsCell* cons;  // указатель на CONS-ячейку
        char atom[ATOM_LEN];  // атом (строка)
    } value;
};

struct ConsCell {
    Reg car;  // голова списка
    Reg cdr;  // хвост списка
};

// Функции для создания узлов
Reg create_atom_reg(const char* value);
Reg create_cons_reg(Reg car, Reg cdr);
ConsCell* create_cons_cell(Reg car, Reg cdr);
// Добавьте эту функцию в ast.h
Reg build_string_node(const char* value);

// Функции для построения AST
Reg build_int_node(const char* value);
Reg build_id_node(const char* value);
Reg build_quote_node(Reg expr);
Reg build_car_node(Reg list);
Reg build_cdr_node(Reg list);
Reg build_cons_node(Reg car, Reg cdr);
Reg build_atom_node(Reg expr);
Reg build_equal_node(Reg left, Reg right);
Reg build_math_node(const char* op, Reg left, Reg right);
Reg build_cond_node(Reg condition, Reg then_expr, Reg else_expr);
Reg build_lambda_node(Reg params, Reg body);
Reg build_let_node(Reg bindings, Reg body);
Reg build_application_node(Reg function, Reg args);

// Вспомогательные функции
void print_ast(Reg node, int depth);
void free_ast(Reg node);
Reg create_nil();

#endif