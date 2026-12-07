/* =====================================================================
   DS LAB TOOLKIT  -  Linked List | Recursion | Searching | Merge Sort
   =====================================================================

   EXAM-E KIVABE USE KORBE:
     1. Task poro. Nicher "TASK -> FUNCTION" table theke function khuje nao.
     2. Oi function (ar proyojon hole Node struct) copy kore nijer main()-e
        call koro. Pura file lagbe na.
     3. Menu diye test kore nite paro (run kore 1 ba 2 chapo).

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
Node *newNode(int x) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->data = x;
    n->next = NULL;      /* default: kono node-er sathe linked na */
    return n;
}

/* ---------------------------------------------------------------------
   insertHead  |  WHEN: "shurute insert koro"  |  TIME: O(1) (sobcheye fast)
   HOW:  age:   head -> [A] -> [B]
         step1: new = [X]
         step2: new->next = head      ([X] -> [A])  <- ORDER IMPORTANT
         step3: head = new            head -> [X] -> [A] -> [B]
   (step2 age, step3 pore. ulta korle puro list hariye jabe!)
   --------------------------------------------------------------------- */
void insertHead(int x) {
    Node *n = newNode(x);
    n->next = head;
    head = n;
}

/* ---------------------------------------------------------------------
   insertTail  |  WHEN: "shesh-e insert koro"  |  TIME: O(n)
   HOW: Prothome shesh node-e jao (jar next == NULL), tar next-e new node.
   Edge case: list empty hole notun node-i head hoye jabe.
   --------------------------------------------------------------------- */
void insertTail(int x) {
    Node *n = newNode(x);
    if (!head) { head = n; return; }     /* empty list edge case */
    Node *t = head;
    while (t->next) t = t->next;         /* t->next NULL hole thamo = last node */
    t->next = n;
}

/* ---------------------------------------------------------------------
   insertPos  |  WHEN: "k-th position-e insert koro" (1-based)  |  O(n)
   HOW: (pos-1)-th node-e jao, tar porei new node boshao:
        t -> [P] -> [Q]   hoy   t -> [P] -> [NEW] -> [Q]
        n->next = t->next;  (age new-ke Q-er sathe jukto koro)
        t->next = n;        (tarpor P-ke new-er sathe)
   --------------------------------------------------------------------- */
void insertPos(int x, int pos) {
    if (pos <= 1 || !head) { insertHead(x); return; }   /* position 1 = head */
    Node *t = head;
    for (int i = 1; i < pos - 1 && t->next; i++) t = t->next;
    Node *n = newNode(x);
    n->next = t->next;
    t->next = n;
}

/* ---------------------------------------------------------------------
   deleteHead  |  WHEN: "prothom node delete"  |  O(1)
   HOW: head-ke temp-e rakho, head ke egiye nao, temp free koro.
        (free age korle porer node-er address haray!)
   --------------------------------------------------------------------- */
void deleteHead() {
    if (!head) { printf("List empty\n"); return; }
    Node *t = head;
    head = head->next;
    free(t);
}

/* ---------------------------------------------------------------------
   deleteTail  |  WHEN: "shesh node delete"  |  O(n)
   HOW: Second-last node-e jao (t->next->next == NULL), last free koro,
        t->next = NULL. (Na korle dangling pointer thakbe!)
   --------------------------------------------------------------------- */
void deleteTail() {
    if (!head) { printf("List empty\n"); return; }
    if (!head->next) { free(head); head = NULL; return; }  /* ekta-i node */
    Node *t = head;
    while (t->next->next) t = t->next;
    free(t->next);
    t->next = NULL;
}

/* ---------------------------------------------------------------------
   deleteVal  |  WHEN: "ei value-ta delete koro"  |  O(n)
   HOW: 2 ta pointer: t (current) ar p (previous).
        Value pele:  p->next = t->next  (t-ke bad diye jukto koro), free(t).
        Jodi p == NULL, mane t-i head, tai head = t->next.
   --------------------------------------------------------------------- */
void deleteVal(int x) {
    Node *t = head, *p = NULL;
    while (t && t->data != x) { p = t; t = t->next; }
    if (!t) { printf("%d not found\n", x); return; }
    if (p) p->next = t->next;
    else head = t->next;           /* head-i delete hocche */
    free(t);
}

/* deletePos  |  WHEN: "k-th position-er node delete" (1-based)  |  O(n)
   HOW: (pos-1)-th node-e jao, tar next-ke bad dao. */
void deletePos(int pos) {
    if (!head || pos < 1) { printf("Invalid\n"); return; }
    if (pos == 1) { deleteHead(); return; }
    Node *t = head;
    for (int i = 1; i < pos - 1 && t->next; i++) t = t->next;
    if (!t->next) { printf("Invalid position\n"); return; }
    Node *d = t->next;             /* d = je node delete hobe */
    t->next = d->next;
    free(d);
}

/* ---------------------------------------------------------------------
   searchList  |  WHEN: "list-e value ache ki, kon position-e?"  |  O(n)
   WHY linear: linked list-e mid-e direct jaowa jay na, tai shurur theke
   ekta ekta kore dekhte hoy.
   Return: 1-based position, na pele -1.
   --------------------------------------------------------------------- */
int searchList(int x) {
    int pos = 1;
    for (Node *t = head; t; t = t->next, pos++)
        if (t->data == x) return pos;
    return -1;
}

/* countList  |  WHEN: "koyta node ache?"  |  O(n)
   HOW: head theke NULL porjonto cholo, protibar counter++ */
int countList() {
    int c = 0;
    for (Node *t = head; t; t = t->next) c++;
    return c;
}

/* ---------------------------------------------------------------------
   reverseList  |  WHEN: "list reverse koro" (link-gulo ulte dao)  |  O(n)
   HOW: 3 pointer: prev, cur, nxt. Protita node-er next ke pechoner
        node-er dike ghurie dao.
        Step (protibar):
          nxt = cur->next;   // age porer node save rakho (na hole hariye jabe)
          cur->next = prev;  // link ulte dao
          prev = cur;        // egiye jao
          cur = nxt;
        Shese prev-i notun head.
   --------------------------------------------------------------------- */
void reverseList() {
    Node *prev = NULL, *cur = head, *nxt;
    while (cur) {
        nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    head = prev;
}

/* display  |  WHEN: list print korte (iterative, shobcheye shoja) */
void display() {
    if (!head) { printf("List empty\n"); return; }
    for (Node *t = head; t; t = t->next) printf("%d -> ", t->data);
    printf("NULL\n");
}

/* =====================================================================
   PART 2: RECURSION  (linked list-er upor)
   =====================================================================
   RECURSION = function nijeke nijei call kore, choto problem niye.
   2 ta jinis thakbei:
     (1) BASE CASE      : kokhon thambe (na dile infinite -> stack overflow)
     (2) RECURSIVE CASE : problem choto kore nijeke call
   Linked list-er base case shobsomoy:  if (!h) ...   (list shesh)
   Recursive case:  h->next niye abar call.

   WHEN recursion? Jokhon problem "ekta-ke handle koro + baki-gulor jonno
   same kaj" -- ei dhoroner. Exam-e "recursively koro" bolle eta use koro.
   ===================================================================== */

/* displayRec: age print, tarpor baki list-er jonno nijeke call.
   Trace: displayRec(10->20) prints 10, then displayRec(20) prints 20,
          then displayRec(NULL) -> base case. */
void displayRec(Node *h) {
    if (!h) { printf("NULL\n"); return; }   /* BASE CASE */
    printf("%d -> ", h->data);
    displayRec(h->next);                    /* RECURSIVE CASE */
}

/* displayReverseRec  |  WHEN: "ulta order-e print koro" (list change na kore)
   TRICK: print-ta recursive call-er POR-e rakho. Tahole shesh node
   age print hoy (call stack ulte feroy). */
void displayReverseRec(Node *h) {
    if (!h) return;
    displayReverseRec(h->next);             /* age bhitore jao */
    printf("%d ", h->data);                /* ferar somoy print */
}

/* countRec: node count = 1 (ekhon-karta) + baki list-er count */
int countRec(Node *h) {
    if (!h) return 0;                       /* khali list-e 0 */
    return 1 + countRec(h->next);
}

/* sumRec: sum = ekhon-karta data + baki list-er sum */
int sumRec(Node *h) {
    if (!h) return 0;
    return h->data + sumRec(h->next);
}

/* searchListRec: pele 1, na pele 0.
   ekhon-karta e match? na hole baki list-e khujo. */
int searchListRec(Node *h, int x) {
    if (!h) return 0;                       /* shesh porjonto pai nai */
    if (h->data == x) return 1;
    return searchListRec(h->next, x);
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
Node *mergeLists(Node *a, Node *b) {
    if (!a) return b;                       /* ekta empty hole onnota-i answer */
    if (!b) return a;
    if (a->data <= b->data) {
        a->next = mergeLists(a->next, b);
        return a;
    }
    b->next = mergeLists(a, b->next);
    return b;
}

/* mergeSortList: majhkhan khujte slow/fast pointer.
   fast 2 step, slow 1 step. fast shesh e pouchle slow majhkhane. */
Node *mergeSortList(Node *h) {
    if (!h || !h->next) return h;           /* BASE CASE: 0/1 node */
    Node *slow = h, *fast = h->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Node *mid = slow->next;                 /* 2nd half-er shuru */
    slow->next = NULL;                      /* list-ke kete dui bhag */
    return mergeLists(mergeSortList(h), mergeSortList(mid));
}

/* =====================================================================
   PART 4: ARRAY - SEARCHING + SORTING
   ===================================================================== */
#define MAX 100
int arr[MAX], n = 0;

void inputArray() {
    printf("How many elements? ");
    scanf("%d", &n);
    if (n > MAX) n = MAX;                   /* array overflow theke bachte */
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
}

void printArray() {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

/* ---------------------------------------------------------------------
   linearSearch  |  WHEN: array SORTED na hole / choto array  |  O(n)
   HOW: shurur theke ekta ekta kore compare. Pele index, na pele -1.
   --------------------------------------------------------------------- */
int linearSearch(int a[], int size, int key) {
    for (int i = 0; i < size; i++)
        if (a[i] == key) return i;
    return -1;
}

/* linearSearchRec: i = ekhon kon index dekhchi.
   BASE: i size-er bahire -> pai nai. Match hole return i. Na hole i+1. */
int linearSearchRec(int a[], int size, int key, int i) {
    if (i >= size) return -1;
    if (a[i] == key) return i;
    return linearSearchRec(a, size, key, i + 1);
}

/* ---------------------------------------------------------------------
   binarySearchIter  |  WHEN: array SORTED (must!)  |  O(log n)
   WHY fast: protibar search space ordhek hoye jay.
   HOW: lo, hi, mid.
        a[mid] == key  -> pelam
        a[mid] <  key  -> key dane ache, lo = mid + 1
        a[mid] >  key  -> key bame ache, hi = mid - 1
        lo > hi hole -> nai.
   mid = lo + (hi-lo)/2  ((lo+hi)/2 er cheye safe, overflow hoy na)
   --------------------------------------------------------------------- */
int binarySearchIter(int a[], int size, int key) {
    int lo = 0, hi = size - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return mid;
        else if (a[mid] < key) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

/* binarySearchRec  |  Same logic, loop-er bodole recursion.
   BASE CASE: lo > hi (search space shesh) -> -1
   Call: binarySearchRec(arr, 0, n - 1, key)  */
int binarySearchRec(int a[], int lo, int hi, int key) {
    if (lo > hi) return -1;                          /* BASE CASE */
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) return mid;
    if (a[mid] < key) return binarySearchRec(a, mid + 1, hi, key);  /* dan dik */
    return binarySearchRec(a, lo, mid - 1, key);                    /* bam dik */
}

/* ---------------------------------------------------------------------
   MERGE SORT (array)  |  WHEN: "sort koro" / binary search-er age sort  | O(n log n)
   mergeSort(a, l, r): a[l..r] sort kore.
     BASE: l >= r (0/1 element) -> kichu korar nai
     m = majhkhan; mergeSort(l..m); mergeSort(m+1..r); merge(l, m, r)
   Example: [38 27 43 3]
            -> [38 27] [43 3]
            -> [38][27] [43][3]
            -> merge: [27 38] [3 43]
            -> merge: [3 27 38 43]
   --------------------------------------------------------------------- */

/* merge: a[l..m] ar a[m+1..r] (dutoi sorted) ke ek sorted kore.
   Temporary L[] R[] te copy, tarpor choto-ta age ene a[]-te boshao. */
void merge(int a[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = a[l + i];
    for (int j = 0; j < n2; j++) R[j] = a[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2)
        a[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];   /* choto-ta nao */
    while (i < n1) a[k++] = L[i++];                   /* baki thaka gulo */
    while (j < n2) a[k++] = R[j++];
}

void mergeSort(int a[], int l, int r) {
    if (l >= r) return;                     /* BASE CASE */
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);                     /* bam half */
    mergeSort(a, m + 1, r);                 /* dan half */
    merge(a, l, m, r);                      /* jora lagao */
}

/* =====================================================================
   PART 5: CLASSIC RECURSION EXAMPLES (viva-te beshi ase)
   ===================================================================== */

/* factorial: n! = n * (n-1)!   BASE: 0! = 1! = 1 */
long factorial(int k) { return k <= 1 ? 1 : k * factorial(k - 1); }

/* fibonacci: fib(k) = fib(k-1) + fib(k-2)   BASE: fib(0)=0, fib(1)=1
   NOTE: khub slow (O(2^n)), tai boro number-e dio na. */
int fib(int k) { return k <= 1 ? k : fib(k - 1) + fib(k - 2); }

/* array sum: sum(size) = last element + sum(size-1)   BASE: size 0 -> 0 */
int sumArrRec(int a[], int size) {
    return size == 0 ? 0 : a[size - 1] + sumArrRec(a, size - 1);
}

/* array max: max = boro(last element, max baki gulor)   BASE: 1 ta element */
int maxArrRec(int a[], int size) {
    if (size == 1) return a[0];
    int m = maxArrRec(a, size - 1);
    return a[size - 1] > m ? a[size - 1] : m;
}

/* =====================================================================
   MENUS (sudhu test korar jonno. Exam-e main()-e shudhu dorkari function
   call korlei cholbe.)
   ===================================================================== */
void listMenu() {
    int ch, x, p;
    do {
        printf("\n--- LINKED LIST ---\n"
               "1 InsertHead  2 InsertTail  3 InsertPos\n"
               "4 DeleteHead  5 DeleteTail  6 DeleteValue  7 DeletePos\n"
               "8 Search  9 Count  10 Reverse  11 Display\n"
               "12 DisplayRec  13 ReverseDisplayRec  14 SumRec  15 MergeSort\n"
               "0 Back\nChoice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: printf("Value: "); scanf("%d", &x); insertHead(x); break;
            case 2: printf("Value: "); scanf("%d", &x); insertTail(x); break;
            case 3: printf("Value, Position: "); scanf("%d %d", &x, &p); insertPos(x, p); break;
            case 4: deleteHead(); break;
            case 5: deleteTail(); break;
            case 6: printf("Value: "); scanf("%d", &x); deleteVal(x); break;
            case 7: printf("Position: "); scanf("%d", &p); deletePos(p); break;
            case 8: printf("Value: "); scanf("%d", &x);
                    p = searchList(x);
                    if (p == -1) printf("Not found\n"); else printf("Found at position %d\n", p);
                    break;
            case 9: printf("Count = %d (rec: %d)\n", countList(), countRec(head)); break;
            case 10: reverseList(); display(); break;
            case 11: display(); break;
            case 12: displayRec(head); break;
            case 13: displayReverseRec(head); printf("\n"); break;
            case 14: printf("Sum = %d\n", sumRec(head)); break;
            case 15: head = mergeSortList(head); display(); break;
        }
    } while (ch != 0);
}

void arrayMenu() {
    int ch, key, idx;
    do {
        printf("\n--- ARRAY / SEARCH / RECURSION ---\n"
               "1 Input array  2 Print array\n"
               "3 Linear search  4 Linear search (rec)\n"
               "5 Merge sort  6 Binary search (iter)  7 Binary search (rec)\n"
               "8 Sum (rec)  9 Max (rec)  10 Factorial  11 Fibonacci\n"
               "0 Back\nChoice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: inputArray(); break;
            case 2: printArray(); break;
            case 3: printf("Key: "); scanf("%d", &key);
                    idx = linearSearch(arr, n, key);
                    if (idx == -1) printf("Not found\n"); else printf("Found at index %d\n", idx);
                    break;
            case 4: printf("Key: "); scanf("%d", &key);
                    idx = linearSearchRec(arr, n, key, 0);
                    if (idx == -1) printf("Not found\n"); else printf("Found at index %d\n", idx);
                    break;
            case 5: mergeSort(arr, 0, n - 1); printf("Sorted: "); printArray(); break;
            case 6: printf("Key (array must be sorted): "); scanf("%d", &key);
                    idx = binarySearchIter(arr, n, key);
                    if (idx == -1) printf("Not found\n"); else printf("Found at index %d\n", idx);
                    break;
            case 7: printf("Key (array must be sorted): "); scanf("%d", &key);
                    idx = binarySearchRec(arr, 0, n - 1, key);
                    if (idx == -1) printf("Not found\n"); else printf("Found at index %d\n", idx);
                    break;
            case 8: printf("Sum = %d\n", sumArrRec(arr, n)); break;
            case 9: if (n > 0) printf("Max = %d\n", maxArrRec(arr, n)); break;
            case 10: printf("Number: "); scanf("%d", &key); printf("%d! = %ld\n", key, factorial(key)); break;
            case 11: printf("Number: "); scanf("%d", &key); printf("fib(%d) = %d\n", key, fib(key)); break;
        }
    } while (ch != 0);
}

int main() {
    int ch;
    do {
        printf("\n===== DS LAB =====\n1 Linked List\n2 Array / Search / Recursion\n0 Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) listMenu();
        else if (ch == 2) arrayMenu();
    } while (ch != 0);
    return 0;
}
