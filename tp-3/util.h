#pragma once

void addChild(void* parent, char* typeName, int typeCode, int count, void* child, ...);

void printTree(int depth, void* root);