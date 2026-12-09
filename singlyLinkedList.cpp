#include<iostream>
using namespace std;

class Node {
public:
	int data;
	Node *next;

	Node(int data){
		this->data = data;
		next = NULL;
	}
};
void insertAtTail(Node* &tail, int data){
	Node *nodeToInsert = new Node(data);
	tail->next = nodeToInsert;
	tail = nodeToInsert;
}
void print(Node *head){
	while(head != NULL){
		cout<<head->data<<" ";
		head = head->next;
	}
}

int main(){

	Node *head = new Node(10);
	Node *tail = head;

	insertAtTail(tail, 9);
	insertAtTail(tail, 23);


	cout<<"list: ";
	print(head);
	cout<<endl;

	return 0;
}