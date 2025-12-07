SOURCE_FILES = lex.yy.c yacc.tab.c util.c lexer.c interpret.cpp
OUTPUT = tree_gen.exe

flex: lex.l
	flex lex.l

bison: yacc.y
	bison -vd --debug yacc.y

tree_gen: flex bison
	gcc $(SOURCE_FILES) -o $(OUTPUT)

compile:
	gcc $(SOURCE_FILES) -o $(OUTPUT)