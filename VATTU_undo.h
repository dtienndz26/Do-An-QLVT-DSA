#pragma once
#include <iostream>
#include "khaibao.h"


enum ActionType {
    THEM,
    SUA,
    XOA
};

struct UndoData {
    ActionType type;
    VATTU data;
};

struct Node {
	UndoData data;
    Node* next;
};

class Undo_Stack {
	private:
	    Node* topNode;
	public:
	    Undo_Stack() {
	        topNode = NULL;
	    }
	    // push
	    void push(UndoData x) {
	        Node* newNode = new Node;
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
	        Node* temp = topNode;
	        topNode = topNode->next;
	        delete temp;
	    }
	    //top
	    UndoData top() {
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
