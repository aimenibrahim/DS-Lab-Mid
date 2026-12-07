
#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;
};

// Insert a node at the end
void insertEnd(Node*& head, int value)
{
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
        return;
    }

    Node* temp = head;

    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = newNode;
}

// Display the linked list
void display(Node* head)
{
    Node* temp = head;

    while (temp != NULL)
    {
        cout << temp->data << " -> ";
        temp = temp->next;
    }

    cout << "NULL" << endl;
}

// Find the middle node using slow and fast pointers
Node* findMiddle(Node* head)
{
    if (head == NULL)
    {
        return NULL;
    }

    Node* slow = head;
    Node* fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

// Detect a cycle using Floyd's algorithm
bool hasCycle(Node* head)
{
    Node* slow = head;
    Node* fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            return true;
        }
    }

    return false;
}

// Delete a linked list without a cycle
void deleteList(Node* head)
{
    while (head != NULL)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main()
{
    Node* head = NULL;

    // Create the linked list
    insertEnd(head, 10);
    insertEnd(head, 20);
    insertEnd(head, 30);
    insertEnd(head, 40);
    insertEnd(head, 50);
    insertEnd(head, 60);
    insertEnd(head, 70);

    cout << "Linked List:" << endl;
    display(head);

    // Find the middle node
    Node* middle = findMiddle(head);

    if (middle != NULL)
    {
        cout << "Middle Node: " << middle->data << endl;
    }
    else
    {
        cout << "The list is empty." << endl;
    }

    // Check the normal list for a cycle
    if (hasCycle(head))
    {
        cout << "Cycle detected." << endl;
    }
    else
    {
        cout << "No cycle detected." << endl;
    }

    // Connect the last node back to node 30
    Node* temp = head;

    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = head->next->next;

    // Check the list again
    if (hasCycle(head))
    {
        cout << "Cycle detected after connecting the last node to 30." << endl;
    }
    else
    {
        cout << "No cycle detected." << endl;
    }

    // Remove the cycle before deleting the nodes
    temp->next = NULL;

    deleteList(head);

    return 0;
}

