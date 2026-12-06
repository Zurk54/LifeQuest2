#include "quest.h"

/* ED14102026. value sigue siendo un entero: el ID de la misión. */
Node *createNode(int value){
    Node *newNode = (Node *) malloc(sizeof(Node));
    if(!newNode) return NULL;
    newNode->value = value;
    newNode->next = newNode->prev = NULL;
    return newNode;
}

int insertFirst(Node **head, int value){
    Node *newNode = createNode(value);
    if(!newNode) return 0;
    newNode->next = *head;
    if(*head != NULL)
        (*head)->prev = newNode;
    *head = newNode;
    return 1;
}

Node *find(Node *temp, int value){
    while(temp != NULL){
        if(temp->value == value) return temp;
        temp = temp->next;
    }
    return NULL;
}

Node *deleteNode(Node *head, int value){
    Node *elem = find(head, value);
    if(elem == NULL) return head;
    if(elem->prev) elem->prev->next = elem->next;
    if(elem->next) elem->next->prev = elem->prev;
    if(head == elem) head = head->next;
    free(elem);
    return head;
}

Node *clear(Node *list){
    while(list != NULL){
        if(list->next != NULL){
            list = list->next;
            free(list->prev);
        }else{
            free(list);
            list = NULL;
        }
    }
    return NULL;
}

/* ED22092026. Distinto nombre de tipo para coexistir con la lista doble. */
int insertSimple(Simple **head, int value){
    Simple *newNode = (Simple *) malloc(sizeof(Simple));
    if(newNode == NULL) return 0;
    newNode->value = value;
    newNode->next = *head;
    *head = newNode;
    return 1;
}

void clearSimple(Simple **head){
    while(*head){
        Simple *current = *head;
        *head = current->next;
        free(current);
    }
}

/* ED22102026. En el ejemplo circular, cero significa éxito. */
static Simple *Create_Node(int value){
    Simple *new_node = (Simple *) malloc(sizeof(Simple));
    if(!new_node) return NULL;
    new_node->value = value;
    new_node->next = new_node;
    return new_node;
}

int Insert_First(Simple **head, int value){
    Simple *new_node = Create_Node(value);
    if(!new_node) return 1;
    if(*head == NULL){
        *head = new_node;
        return 0;
    }
    Simple *current = *head;
    while(current->next != *head) current = current->next;
    current->next = new_node;
    new_node->next = *head;
    *head = new_node;
    return 0;
}

void clearCircle(Simple **head){
    if(!*head) return;
    Simple *current = (*head)->next;
    while(current != *head){
        Simple *prev = current;
        current = current->next;
        free(prev);
    }
    free(*head);
    *head = NULL;
}

Habito *agregarHabito(Habito **head){
    Habito *nuevo = (Habito *) calloc(1, sizeof(Habito));
    if(!nuevo) return NULL;
    if(!*head){
        nuevo->next = nuevo->prev = nuevo;
        *head = nuevo;
    }else{
        nuevo->prev = (*head)->prev;
        nuevo->next = *head;
        nuevo->prev->next = nuevo;
        (*head)->prev = nuevo;
    }
    return nuevo;
}

void borrarHabito(Habito **head, Habito *elem){
    if(elem->next == elem) *head = NULL;
    else{
        elem->prev->next = elem->next;
        elem->next->prev = elem->prev;
        if(*head == elem) *head = elem->next;
    }
    free(elem);
}

/* ed03112026 ldc. Se conserva el recorrido inverso de clear. */
Habito *clearHabitos(Habito *head){
    if(!head) return NULL;
    Habito *temp = head->prev;
    while(temp != head){
        temp = temp->prev;
        free(temp->next);
    }
    free(head);
    return NULL;
}
