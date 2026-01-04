#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include "Node.h"
#include<iostream>

using namespace std;

class LinkedList{
    private:
    Node * head;
    Node * tail;
    Node * getNode(int data){
        if(head == nullptr){
            return nullptr;
        }
        Node * curr = head;
        while(curr != nullptr && curr->data != data){
            curr = curr->next;
        }
        return curr;
    }
    void removeNode(Node * node){
        if(node ==  head){
            if(node == tail){
                head = nullptr;
                tail = nullptr;
            }else{
            node->next->prev = nullptr;
            head = node->next;
            }
        }else if(node == tail){
            tail = node->prev;
            tail->next = nullptr;
        }else{
            node->next->prev = node->prev;
            node->prev->next = node->next;
        }

        delete node;
    }
    public:
    
    LinkedList(){
        head = nullptr;
        tail = nullptr;
    }

    ~LinkedList(){
        this->removeAllNodes();
    }

    LinkedList(const LinkedList& other){
        head = nullptr;
        tail = nullptr;

        Node * curr = other.head;
        while(curr != nullptr){
            this->add(curr->data);
            curr = curr->next;
        }
    }


    void add(int data){
        Node * newnode = new Node(data);
        if(head == nullptr){
            head = tail = newnode;
            return;
        }
        tail->next = newnode;
        newnode->prev = tail;
        tail = newnode;

    }

    void remove(int data){
        Node * curr = head;
        while(curr != nullptr && curr->data != data){
            curr = curr->next;
        }
        if(curr == nullptr){
            cout << "No node with this data"<<endl;
            return;
        }
        this->removeNode(curr);
    }


    void removeAll(int data){
        Node * curr = head;
        while(curr != nullptr){
            if(curr->data == data){
                Node * temp = curr;
                curr = curr->next;
                this->removeNode(temp);
            }else{
            curr = curr->next;
            }
        }
    }

    

    void insertAfter(int data , int afterdata){
        Node * curr = this->getNode(afterdata);
        if(curr == nullptr){
            cout << "There are no nodes with this value in the list"<<endl;
            return;
        }
        Node * newNode = new Node(data);
        if(curr == tail){
            newNode->prev = curr;
            curr->next = newNode;
            tail = newNode;
            return;
        }
        newNode->next = curr->next;
        newNode->prev = curr;
        curr->next->prev = newNode;
        curr->next = newNode;

    }

    void insertBefore(int data , int beforedata){
        Node * curr = this->getNode(beforedata);
        if(curr == nullptr){
            cout << "There are no nodes with this value in the list"<<endl;
            return;
        }
        Node * newNode = new Node(data);
        if(curr == head){
            newNode->next = curr;
            curr->prev = newNode;
            head = newNode;
            return;
        }

        newNode->next = curr;
        newNode->prev = curr->prev;
        curr->prev->next = newNode;
        curr->prev = newNode;
    }

    int getDataByIndex(int ind){
        if(head == nullptr){
            cout << "There are no nodes in the list"<<endl;
            return 0;
        }
        int counter = 0;
        Node * curr = head;
        while(curr!=nullptr && counter != ind){
            curr = curr->next;
            counter++;
        }
        if(curr == nullptr){
            cout << "There is no such index in the list"<<endl;
            return 0;
        }
        return curr->data;
        
    }

    void removeAllNodes(){
        if(head == nullptr){
            cout << "There are no nodes in the list"<<endl;
            return;
        }
        Node * temp = head;
        Node * curr = head->next;
        while(temp != nullptr && curr != nullptr){
            delete temp;
            temp = curr;
            curr = curr->next;
        }
        delete temp;
        head = nullptr;
        tail = nullptr;
    }


    void display(){
        Node * curr = head;
        while(curr != nullptr){
            cout << curr->data << "  ";
            curr = curr->next;
        }
        cout << endl;
    }

    int GetCount(){
        if(head == nullptr){
            return 0;
        }
        int counter = 0;
        Node * curr = head;
        while(curr != nullptr){
            counter++;
            curr = curr->next;
        }
        return counter;
    }

    void bubbleSort(){
        if(head == nullptr){
            cout << "Linked List is empty"<<endl;
            return;
        }
        cout << "===========Bubble Sort=========="<<endl;
        int cnt = GetCount();
        Node * last = tail;
        for(int i=0;i<cnt;i++){
            Node * curr = head;
            bool isSorted = true;
        while(curr->next != nullptr && curr != last){
            if(curr->data > curr->next->data){
                int temp = curr->data;
                curr->data = curr->next->data;
                curr->next->data = temp;
                isSorted = false;
            }
            curr = curr->next;
        }
        if(isSorted == true){
            break;
        }
        last = last->prev;
        display();
    }
    }

    void selectionSort(){
        if(head == nullptr){
            cout << "Linked List is empty"<<endl;
            return;
        }
        cout << "===========Selection Sort=========="<<endl;
        int cnt = GetCount();
        Node * last = tail;
        for(int i=0;i<cnt;i++){
            Node * maxCurr = head;
            Node * curr = head;
            bool isSorted = true;
            while(curr->next != nullptr && curr!=last){
                if(maxCurr->data < curr->data){
                    maxCurr = curr;
                }
                curr=curr->next;
            }
            if(maxCurr->data < last->data) {
                maxCurr = last;
            }
            cout << maxCurr->data<<" "<<endl;
            if(maxCurr!=last && maxCurr->data > last->data){
                int temp = maxCurr->data;
                maxCurr->data = last->data;
                last->data = temp;
                isSorted = false;
            }
            /*if(isSorted == true){
            break;
            }*/
            last = last->prev;
            display();
        }

    }

    void insertionSort(){
        if(head == nullptr){
            cout << "Linked List is empty"<<endl;
            return;
        }
        cout << "===========Insertion Sort=========="<<endl;
        int cnt = GetCount();
        Node * curr = head;
        while(curr != nullptr){
            cout << curr->data <<endl;
            if(curr->prev!=nullptr && curr->data < curr->prev->data ){
                //cout << "here=="<<endl;
                Node * temp = curr;
                while(temp->prev!=nullptr &&temp->data < temp->prev->data){
                    int t = temp->data;
                    temp->data = temp->prev->data;
                    temp->prev->data = t;
                    //display();
                    temp = temp->prev;
                }
            }
            //cout << curr->data<<endl;
            curr = curr->next;
            display();
        }
    }


    int linearSearch(int data){
        if(head == nullptr){
            cout<<"Linked List is empty"<<endl;
            return -10;
        }
        Node * curr = head;
        while(curr!=nullptr && curr->data == data){
            curr = curr->next;
        }
        if(curr == nullptr){
            cout << "This data is not found" << endl;
            return -10;
        }
        cout << "The data " << data <<" is found"<<endl;
        return curr->data;
    }

    int binarySearch(int data){
        if(head == nullptr){
            cout<<"Linked List is empty"<<endl;
            return -1;
        }
        //insertionSort();
        int cnt = GetCount();
        int l=0 , r=cnt-1;
        cout << "===========Binary Search========== "<<data<<endl;
        while(l<=r){
            int mid = (l+r)/2;
            int result = getDataByIndex(mid);
            if(result < data){
                l=mid+1;
            }else if(result > data){
                r=mid-1;
            }else{
                cout << "The data " << data <<" is found"<<endl;
                return mid;
            }
        }
        cout << "This data is not found" << endl;
        return -1;
        
    }

};

#endif