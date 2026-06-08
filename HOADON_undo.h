#pragma once
#include <iostream>
#include "khaibao.h"
#include "VATTU_undo.h"


struct UndoDataHD {
    ActionType type;
    CT_HOADON data;
};

struct NodeHD {
	UndoDataHD data;
    NodeHD* next;
};

class Undo_StackHD {
	private:
	    NodeHD* topNode;
	public:
	    Undo_StackHD() {
	        topNode = NULL;
	    }
	    // push
	    void push(UndoDataHD x) {
	        NodeHD* newNode = new NodeHD;
	        newNode->data = x;
	        newNode->next = topNode;
	        topNode = newNode;
	    }
	    // pop
	    void pop() {
	        if (topNode == NULL) {
	            return;
	        }
	        NodeHD* temp = topNode;
	        topNode = topNode->next;
	        delete temp;
	    }
	    //top
	    UndoDataHD& top() {
	        return topNode->data;
	    }
	    //empty
	    bool empty() {
        	return topNode == NULL;
    	}
};
