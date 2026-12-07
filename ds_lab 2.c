/* =====================================================================
   DS LAB TOOLKIT  -  Linked List | Recursion | Searching | Merge Sort
   =====================================================================

   EXAM-E KIVABE USE KORBE:
     1. Task poro. Nicher "TASK -> FUNCTION" table theke function khuje nao.
     2. Oi function (ar proyojon hole Node struct) copy kore nijer main()-e
        call koro. Pura file lagbe na.
     3. Menu diye test kore nite paro (run kore 1 ba 2 chapo).

   VARIABLE NAME GUIDE (poroborti code-e egulo bar bar ashbe):
     head        = list-er prothom node
     current     = ekhon je node-e achi (traverse korar somoy)
     previous    = current-er ager node
     nextNode    = current-er porer node (reverse-e save rakhar jonno)
     node        = notun banano node
     value       = je number insert/delete/search korbo
     position    = list-er position (1 theke shuru)
     index       = array-er index (0 theke shuru)
     target      = array-te je number khujchi
     left/right  = array-er range-er shuru ar shesh
     middle      = range-er majhkhan

   TASK -> FUNCTION (quick table)
   ---------------------------------------------------------------
   "List-er shurute add koro"        -> insertHead
   "List-er shesh-e add koro"        -> insertTail
   "Nirdishto position-e add koro"   -> insertPos
   "Prothom/shesh node delete koro"  -> deleteHead / deleteTail
   "Ekta value delete koro"          -> deleteVal
   "Position dhore delete koro"      -> deletePos
   "Value khuje ber koro (list)"     -> searchList / searchListRec
   "Node gono"                       -> countList / countRec
   "List ulta koro (reverse)"        -> reverseList
   "Ulta kore print koro"            -> displayReverseRec (list ulte na)
   "List-er sum"                     -> sumRec
   "List sort koro"                  -> mergeSortList
   "Array-te search (unsorted)"      -> linearSearch
   "Array-te search (sorted)"        -> binarySearchIter / binarySearchRec
   "Array sort koro"                 -> mergeSort
   "Factorial / Fibonacci"           -> factorial / fib
   ===================================================================== */

#include <stdio.h>
#include <stdlib.h>   /* malloc, free-er jonno */

/* =====================================================================
   PART 1: LINKED LIST (singly)
   =====================================================================
   IDEA: Prottek node-e 2 ta jinis: data ar next (porer node-er address).
         Shesh node-er next = NULL.

         head
          |
          v
        [10|*]--->[20|*]--->[30|NULL]

   WHY LINKED LIST? Array-er size fixed. Linked list-e size dynamic,
   shurute insert/delete O(1) (kono shift lage na).
   WHY NOT? Random access nai (index diye direct jaowa jay na), tai
   binary search linked list-e kora jay na.
   ===================================================================== */
typedef struct Node {
    int data;
    struct Node *next;   /* struct Node *, karon Node typedef ekhono complete hoy nai */
} Node;

Node *head = NULL;       /* NULL mane list empty */

/* Notun node banano. Protita insert function eta use kore.
   malloc = heap-e jayga nao (function shesh holeo node thake). */
Node *newNode(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = value;
    node->next = NULL;   /* default: kono node-er sathe linked na */
    return node;
}

/* ---------------------------------------------------------------------
   insertHead  |  WHEN: "shurute insert koro"  |  TIME: O(1) (sobcheye fast)
   HOW:  age:   head -> [A] -> [B]
         step1: node = [X]
         step2: node->next = head     ([X] -> [A])  <- ORDER IMPORTANT
         step3: head = node           head -> [X] -> [A] -> [B]
   (step2 age, step3 pore. ulta korle puro list hariye jabe!)
   --------------------------------------------------------------------- */
void insertHead(int value) {
    Node *node = newNode(value);
    node->next = head;
    head = node;
}

/* ---------------------------------------------------------------------
   insertTail  |  WHEN: "shesh-e insert koro"  |  TIME: O(n)
   HOW: Prothome shesh node-e jao (jar next == NULL), tar next-e notun node.
   Edge case: list empty hole notun node-i head hoye jabe.
   --------------------------------------------------------------------- */
void insertTail(int value) {
    Node *node = newNode(value);
    if (!head) { head = node; return; }          /* empty list edge case */
    Node *last = head;
    while (last->next) last = last->next;        /* last->next NULL hole thamo = last node */
    last->next = node;
}

/* ---------------------------------------------------------------------
   insertPos  |  WHEN: "k-th position-e insert koro" (1-based)  |  O(n)
   HOW: (position-1)-th node-e jao (previous), tar porei notun node boshao:
        previous -> [P] -> [Q]   hoy   previous -> [P] -> [NEW] -> [Q]
        node->next = previous->next;  (age notun node-ke Q-er sathe jukto koro)
        previous->next = node;        (tarpor P-ke notun node-er sathe)
   --------------------------------------------------------------------- */
void insertPos(int value, int position) {
    if (position <= 1 || !head) { insertHead(value); return; }   /* position 1 = head */
    Node *previous = head;
    for (int step = 1; step < position - 1 && previous->next; step++)
        previous = previous->next;
    Node *node = newNode(value);
    node->next = previous->next;
    previous->next = node;
}

/* ---------------------------------------------------------------------
   deleteHead  |  WHEN: "prothom node delete"  |  O(1)
   HOW: head-ke toDelete-e rakho, head ke egiye nao, toDelete free koro.
        (free age korle porer node-er address haray!)
   --------------------------------------------------------------------- */
void deleteHead() {
    if (!head) { printf("List empty\n"); return; }
    Node *toDelete = head;
    head = head->next;
    free(toDelete);
}

/* ---------------------------------------------------------------------
   deleteTail  |  WHEN: "shesh node delete"  |  O(n)
   HOW: Second-last node-e jao (secondLast->next->next == NULL),
        last node free koro, secondLast->next = NULL.
        (Na korle dangling pointer thakbe!)
   --------------------------------------------------------------------- */
void deleteTail() {
    if (!head) { printf("List empty\n"); return; }
    if (!head->next) { free(head); head = NULL; return; }  /* ekta-i node */
    Node *secondLast = head;
    while (secondLast->next->next) secondLast = secondLast->next;
    free(secondLast->next);
    secondLast->next = NULL;
}

/* ---------------------------------------------------------------------
   deleteVal  |  WHEN: "ei value-ta delete koro"  |  O(n)
   HOW: 2 ta pointer: current (ekhon-kar node) ar previous (tar ager node).
        Value pele:  previous->next = current->next  (current-ke bad diye
        jukto koro), tarpor free(current).
        Jodi previous == NULL, mane current-i head, tai head = current->next.
   --------------------------------------------------------------------- */
void deleteVal(int value) {
    Node *current = head, *previous = NULL;
    while (current && current->data != value) {
        previous = current;
        current = current->next;
    }
    if (!current) { printf("%d not found\n", value); return; }
    if (previous) previous->next = current->next;
    else head = current->next;           /* head-i delete hocche */
    free(current);
}

/* deletePos  |  WHEN: "k-th position-er node delete" (1-based)  |  O(n)
   HOW: (position-1)-th node-e jao (previous), tar next-ke (toDelete) bad dao. */
void deletePos(int position) {
    if (!head || position < 1) { printf("Invalid\n"); return; }
    if (position == 1) { deleteHead(); return; }
    Node *previous = head;
    for (int step = 1; step < position - 1 && previous->next; step++)
        previous = previous->next;
    if (!previous->next) { printf("Invalid position\n"); return; }
    Node *toDelete = previous->next;     /* je node delete hobe */
    previous->next = toDelete->next;
    free(toDelete);
}

/* ---------------------------------------------------------------------
   searchList  |  WHEN: "list-e value ache ki, kon position-e?"  |  O(n)
   WHY linear: linked list-e mid-e direct jaowa jay na, tai shurur theke
   ekta ekta kore dekhte hoy.
   Return: 1-based position, na pele -1.
   --------------------------------------------------------------------- */
int searchList(int value) {
    int position = 1;
    for (Node *current = head; current; current = current->next, position++)
        if (current->data == value) return position;
    return -1;
}

/* countList  |  WHEN: "koyta node ache?"  |  O(n)
   HOW: head theke NULL porjonto cholo, protibar count++ */
int countList() {
    int count = 0;
    for (Node *current = head; current; current = current->next) count++;
    return count;
}

/* ---------------------------------------------------------------------
   reverseList  |  WHEN: "list reverse koro" (link-gulo ulte dao)  |  O(n)
   HOW: 3 pointer: previous, current, nextNode. Protita node-er next ke
        pechoner node-er dike ghurie dao.
        Step (protibar):
          nextNode = current->next;   // age porer node save rakho (na hole hariye jabe)
          current->next = previous;   // link ulte dao
          previous = current;         // egiye jao
          current = nextNode;
        Shese previous-i notun head.
   --------------------------------------------------------------------- */
void reverseList() {
    Node *previous = NULL, *current = head, *nextNode;
    while (current) {
        nextNode = current->next;
        current->next = previous;
        previous = current;
        current = nextNode;
    }
    head = previous;
}

/* display  |  WHEN: list print korte (iterative, shobcheye shoja) */
void display() {
    if (!head) { printf("List empty\n"); return; }
    for (Node *current = head; current; current = current->next)
        printf("%d -> ", current->data);
    printf("NULL\n");
}

/* =====================================================================
   PART 2: RECURSION  (linked list-er upor)
   =====================================================================
   RECURSION = function nijeke nijei call kore, choto problem niye.
   2 ta jinis thakbei:
     (1) BASE CASE      : kokhon thambe (na dile infinite -> stack overflow)
     (2) RECURSIVE CASE : problem choto kore nijeke call
   Linked list-er base case shobsomoy:  if (!current) ...   (list shesh)
   Recursive case:  current->next niye abar call.

   WHEN recursion? Jokhon problem "ekta-ke handle koro + baki-gulor jonno
   same kaj" -- ei dhoroner. Exam-e "recursively koro" bolle eta use koro.
   ===================================================================== */

/* displayRec: age print, tarpor baki list-er jonno nijeke call.
   Trace: displayRec(10->20) prints 10, then displayRec(20) prints 20,
          then displayRec(NULL) -> base case. */
void displayRec(Node *current) {
    if (!current) { printf("NULL\n"); return; }   /* BASE CASE */
    printf("%d -> ", current->data);
    displayRec(current->next);                    /* RECURSIVE CASE */
}

/* displayReverseRec  |  WHEN: "ulta order-e print koro" (list change na kore)
   TRICK: print-ta recursive call-er POR-e rakho. Tahole shesh node
   age print hoy (call stack ulte feroy). */
void displayReverseRec(Node *current) {
    if (!current) return;
    displayReverseRec(current->next);             /* age bhitore jao */
    printf("%d ", current->data);                 /* ferar somoy print */
}

/* countRec: node count = 1 (ekhon-karta) + baki list-er count */
int countRec(Node *current) {
    if (!current) return 0;                       /* khali list-e 0 */
    return 1 + countRec(current->next);
}

/* sumRec: sum = ekhon-karta data + baki list-er sum */
int sumRec(Node *current) {
    if (!current) return 0;
    return current->data + sumRec(current->next);
}

/* searchListRec: pele 1, na pele 0.
   ekhon-karta e match? na hole baki list-e khujo. */
int searchListRec(Node *current, int value) {
    if (!current) return 0;                       /* shesh porjonto pai nai */
    if (current->data == value) return 1;
    return searchListRec(current->next, value);
}

/* =====================================================================
   PART 3: MERGE SORT (linked list-er version)
   =====================================================================
   DIVIDE & CONQUER:
     1. DIVIDE : list-ke majhkhan theke 2 bhag koro
     2. CONQUER: dui bhag-ke recursively sort koro
     3. MERGE  : 2 ta sorted list ke ek-e merge koro
   Base case: 0 ba 1 ta node thakle ager-i sorted.
   TIME: O(n log n)
   WHY merge sort linked list-e? Quick sort-e random access lage, merge
   sort-e lage na. Tai linked list-er jonno eta bhalo.
   ===================================================================== */

/* mergeLists: 2 ta SORTED list merge kore ek sorted list.
   Je list-er prothom value choto, seta niye baki-ta-r sathe recursively merge. */
Node *mergeLists(Node *firstList, Node *secondList) {
    if (!firstList) return secondList;      /* ekta empty hole onnota-i answer */
    if (!secondList) return firstList;
    if (firstList->data <= secondList->data) {
        firstList->next = mergeLists(firstList->next, secondList);
        return firstList;
    }
    secondList->next = mergeLists(firstList, secondList->next);
    return secondList;
}

/* mergeSortList: majhkhan khujte slow/fast pointer.
   fast 2 step, slow 1 step. fast shesh e pouchle slow majhkhane. */
Node *mergeSortList(Node *start) {
    if (!start || !start->next) return start;       /* BASE CASE: 0/1 node */
    Node *slow = start, *fast = start->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Node *secondHalf = slow->next;          /* 2nd half-er shuru */
    slow->next = NULL;                      /* list-ke kete dui bhag */
    return mergeLists(mergeSortList(start), mergeSortList(secondHalf));
}

/* =====================================================================
   PART 4: ARRAY - SEARCHING + SORTING
   ===================================================================== */
#define MAX_SIZE 100
int numbers[MAX_SIZE];     /* amader main array */
int arraySize = 0;         /* array-te koyta element ache */

void inputArray() {
    printf("How many elements? ");
    scanf("%d", &arraySize);
    if (arraySize > MAX_SIZE) arraySize = MAX_SIZE;   /* array overflow theke bachte */
    printf("Enter %d elements: ", arraySize);
    for (int index = 0; index < arraySize; index++)
        scanf("%d", &numbers[index]);
}

void printArray() {
    for (int index = 0; index < arraySize; index++)
        printf("%d ", numbers[index]);
    printf("\n");
}

/* ---------------------------------------------------------------------
   linearSearch  |  WHEN: array SORTED na hole / choto array  |  O(n)
   HOW: shurur theke ekta ekta kore compare. Pele index, na pele -1.
   --------------------------------------------------------------------- */
int linearSearch(int array[], int size, int target) {
    for (int index = 0; index < size; index++)
        if (array[index] == target) return index;
    return -1;
}

/* linearSearchRec: index = ekhon kon index dekhchi.
   BASE: index size-er bahire -> pai nai. Match hole return index.
   Na hole index+1 diye abar call.  Call: linearSearchRec(numbers, n, t, 0) */
int linearSearchRec(int array[], int size, int target, int index) {
    if (index >= size) return -1;
    if (array[index] == target) return index;
    return linearSearchRec(array, size, target, index + 1);
}

/* ---------------------------------------------------------------------
   binarySearchIter  |  WHEN: array SORTED (must!)  |  O(log n)
   WHY fast: protibar search space ordhek hoye jay.
   HOW: left, right, middle.
        array[middle] == target  -> pelam
        array[middle] <  target  -> target dane ache, left = middle + 1
        array[middle] >  target  -> target bame ache, right = middle - 1
        left > right hole -> nai.
   middle = left + (right-left)/2  ((left+right)/2 er cheye safe, overflow hoy na)
   --------------------------------------------------------------------- */
int binarySearchIter(int array[], int size, int target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int middle = left + (right - left) / 2;
        if (array[middle] == target) return middle;
        else if (array[middle] < target) left = middle + 1;
        else right = middle - 1;
    }
    return -1;
}

/* binarySearchRec  |  Same logic, loop-er bodole recursion.
   BASE CASE: left > right (search space shesh) -> -1
   Call: binarySearchRec(numbers, 0, arraySize - 1, target)  */
int binarySearchRec(int array[], int left, int right, int target) {
    if (left > right) return -1;                          /* BASE CASE */
    int middle = left + (right - left) / 2;
    if (array[middle] == target) return middle;
    if (array[middle] < target)
        return binarySearchRec(array, middle + 1, right, target);   /* dan dik */
    return binarySearchRec(array, left, middle - 1, target);        /* bam dik */
}

/* ---------------------------------------------------------------------
   MERGE SORT (array)  |  WHEN: "sort koro" / binary search-er age sort  | O(n log n)
   mergeSort(array, left, right): array[left..right] sort kore.
     BASE: left >= right (0/1 element) -> kichu korar nai
     middle = majhkhan; mergeSort(left..middle); mergeSort(middle+1..right);
     merge(left, middle, right)
   Example: [38 27 43 3]
            -> [38 27] [43 3]
            -> [38][27] [43][3]
            -> merge: [27 38] [3 43]
            -> merge: [3 27 38 43]
   --------------------------------------------------------------------- */

/* merge: array[left..middle] ar array[middle+1..right] (dutoi sorted) ke
   ek sorted kore.
   Temporary leftPart[] rightPart[] te copy, tarpor choto-ta age ene
   array[]-te boshao. */
void merge(int array[], int left, int middle, int right) {
    int leftSize = middle - left + 1;
    int rightSize = right - middle;
    int leftPart[leftSize], rightPart[rightSize];

    for (int i = 0; i < leftSize; i++)  leftPart[i]  = array[left + i];
    for (int i = 0; i < rightSize; i++) rightPart[i] = array[middle + 1 + i];

    int leftIndex = 0;        /* leftPart-e ekhon kothay */
    int rightIndex = 0;       /* rightPart-e ekhon kothay */
    int mergedIndex = left;   /* array-te kothay boshabo */

    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (leftPart[leftIndex] <= rightPart[rightIndex])
            array[mergedIndex++] = leftPart[leftIndex++];     /* choto-ta nao */
        else
            array[mergedIndex++] = rightPart[rightIndex++];
    }
    while (leftIndex < leftSize)   array[mergedIndex++] = leftPart[leftIndex++];    /* baki thaka gulo */
    while (rightIndex < rightSize) array[mergedIndex++] = rightPart[rightIndex++];
}

void mergeSort(int array[], int left, int right) {
    if (left >= right) return;                      /* BASE CASE */
    int middle = left + (right - left) / 2;
    mergeSort(array, left, middle);                 /* bam half */
    mergeSort(array, middle + 1, right);            /* dan half */
    merge(array, left, middle, right);              /* jora lagao */
}

/* =====================================================================
   PART 5: CLASSIC RECURSION EXAMPLES (viva-te beshi ase)
   ===================================================================== */

/* factorial: n! = n * (n-1)!   BASE: 0! = 1! = 1 */
long factorial(int number) {
    if (number <= 1) return 1;
    return number * factorial(number - 1);
}

/* fibonacci: fib(n) = fib(n-1) + fib(n-2)   BASE: fib(0)=0, fib(1)=1
   NOTE: khub slow (O(2^n)), tai boro number-e dio na. */
int fib(int number) {
    if (number <= 1) return number;
    return fib(number - 1) + fib(number - 2);
}

/* array sum: sum(size) = last element + sum(size-1)   BASE: size 0 -> 0 */
int sumArrRec(int array[], int size) {
    if (size == 0) return 0;
    return array[size - 1] + sumArrRec(array, size - 1);
}

/* array max: max = boro(last element, max baki gulor)   BASE: 1 ta element */
int maxArrRec(int array[], int size) {
    if (size == 1) return array[0];
    int maxOfRest = maxArrRec(array, size - 1);
    return (array[size - 1] > maxOfRest) ? array[size - 1] : maxOfRest;
}

/* =====================================================================
   MENUS (sudhu test korar jonno. Exam-e main()-e shudhu dorkari function
   call korlei cholbe.)
   ===================================================================== */
void listMenu() {
    int choice, value, position;
    do {
        printf("\n--- LINKED LIST ---\n"
               "1 InsertHead  2 InsertTail  3 InsertPos\n"
               "4 DeleteHead  5 DeleteTail  6 DeleteValue  7 DeletePos\n"
               "8 Search  9 Count  10 Reverse  11 Display\n"
               "12 DisplayRec  13 ReverseDisplayRec  14 SumRec  15 MergeSort\n"
               "0 Back\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: printf("Value: "); scanf("%d", &value); insertHead(value); break;
            case 2: printf("Value: "); scanf("%d", &value); insertTail(value); break;
            case 3: printf("Value, Position: "); scanf("%d %d", &value, &position);
                    insertPos(value, position); break;
            case 4: deleteHead(); break;
            case 5: deleteTail(); break;
            case 6: printf("Value: "); scanf("%d", &value); deleteVal(value); break;
            case 7: printf("Position: "); scanf("%d", &position); deletePos(position); break;
            case 8: printf("Value: "); scanf("%d", &value);
                    position = searchList(value);
                    if (position == -1) printf("Not found\n");
                    else printf("Found at position %d\n", position);
                    break;
            case 9: printf("Count = %d (rec: %d)\n", countList(), countRec(head)); break;
            case 10: reverseList(); display(); break;
            case 11: display(); break;
            case 12: displayRec(head); break;
            case 13: displayReverseRec(head); printf("\n"); break;
            case 14: printf("Sum = %d\n", sumRec(head)); break;
            case 15: head = mergeSortList(head); display(); break;
        }
    } while (choice != 0);
}

void arrayMenu() {
    int choice, target, foundIndex, number;
    do {
        printf("\n--- ARRAY / SEARCH / RECURSION ---\n"
               "1 Input array  2 Print array\n"
               "3 Linear search  4 Linear search (rec)\n"
               "5 Merge sort  6 Binary search (iter)  7 Binary search (rec)\n"
               "8 Sum (rec)  9 Max (rec)  10 Factorial  11 Fibonacci\n"
               "0 Back\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: inputArray(); break;
            case 2: printArray(); break;
            case 3: printf("Target: "); scanf("%d", &target);
                    foundIndex = linearSearch(numbers, arraySize, target);
                    if (foundIndex == -1) printf("Not found\n");
                    else printf("Found at index %d\n", foundIndex);
                    break;
            case 4: printf("Target: "); scanf("%d", &target);
                    foundIndex = linearSearchRec(numbers, arraySize, target, 0);
                    if (foundIndex == -1) printf("Not found\n");
                    else printf("Found at index %d\n", foundIndex);
                    break;
            case 5: mergeSort(numbers, 0, arraySize - 1);
                    printf("Sorted: "); printArray(); break;
            case 6: printf("Target (array must be sorted): "); scanf("%d", &target);
                    foundIndex = binarySearchIter(numbers, arraySize, target);
                    if (foundIndex == -1) printf("Not found\n");
                    else printf("Found at index %d\n", foundIndex);
                    break;
            case 7: printf("Target (array must be sorted): "); scanf("%d", &target);
                    foundIndex = binarySearchRec(numbers, 0, arraySize - 1, target);
                    if (foundIndex == -1) printf("Not found\n");
                    else printf("Found at index %d\n", foundIndex);
                    break;
            case 8: printf("Sum = %d\n", sumArrRec(numbers, arraySize)); break;
            case 9: if (arraySize > 0) printf("Max = %d\n", maxArrRec(numbers, arraySize)); break;
            case 10: printf("Number: "); scanf("%d", &number);
                     printf("%d! = %ld\n", number, factorial(number)); break;
            case 11: printf("Number: "); scanf("%d", &number);
                     printf("fib(%d) = %d\n", number, fib(number)); break;
        }
    } while (choice != 0);
}

int main() {
    int choice;
    do {
        printf("\n===== DS LAB =====\n1 Linked List\n2 Array / Search / Recursion\n0 Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) listMenu();
        else if (choice == 2) arrayMenu();
    } while (choice != 0);
    return 0;
}
