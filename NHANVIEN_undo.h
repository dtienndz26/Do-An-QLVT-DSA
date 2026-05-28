#pragma once
#include <iostream>
#include "khaibao.h"
#include "VATTU_undo.h"


struct UndoDataNV {
    ActionType type;
    NHANVIEN data;
};

struct NodeNV {
	UndoDataNV data;
    NodeNV* next;
};

class Undo_StackNV {
	private:
	    NodeNV* topNode;
	public:
	    Undo_StackNV() {
	        topNode = NULL;
	    }
	    // push
	    void push(UndoDataNV x) {
	        NodeNV* newNode = new NodeNV;
	        newNode->data = x;
	        newNode->next = topNode;
	        topNode = newNode;
	    }
	    // pop
	    void pop() {
	        if (topNode == NULL) {
	            cout << "Stack rong\n";
	            return;
	        }
	        NodeNV* temp = topNode;
	        topNode = topNode->next;
	        delete temp;
	    }
	    //top
	    UndoDataNV top() {
	        if (topNode == NULL) {
	            cout << "Stack rong\n";
	        }
	        else return topNode->data;
	    }
	    //empty
	    bool empty() {
        	return topNode == NULL;
    	}
};
