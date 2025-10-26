#include <stdio.h>
#include <stdlib.h>
#include <ctype.h> // For toupper()

// 1. Define the stack node structure
typedef struct node {
    int info; // Data field (inf from the flowchart)
    struct node *next; // Pointer to the next node
} Node;

// Global pointer to the top of the stack
Node *top = NULL; 

// --- Function Prototypes ---
void push(Node *newNode);
void display();

// --- Main Function ---
int main() {
    char ch = 'y'; // Initialization for loop
    int inf;       // Data to be stored (inf from flowchart)
    Node *newNode; // Pointer for the newly created node

    // Flowchart's main loop: ch == 'y' || 'Y'
    while (toupper(ch) == 'Y') {
        
        // 2. print("tambah node")
        printf("\nTambahkan node? (Y/N): ");
        
        // 3. input ch
        // Read the character and consume the newline
        if (scanf(" %c", &ch) != 1) { 
            printf("Input error.\n");
            break;
        }

        // Check if the loop should END (ch != 'y' || 'Y')
        if (toupper(ch) != 'Y') {
            break; 
        }

        // 4. inf (Input data)
        printf("Masukkan nilai integer (inf): ");
        if (scanf("%d", &inf) != 1) {
            printf("Input nilai tidak valid. Program berakhir.\n");
            // Set ch to 'N' to break the loop
            ch = 'N'; 
            continue; 
        }

        // 5. newNode = malloc(sizeof(Node)) - (newNode[inf] in flowchart)
        newNode = (Node *)malloc(sizeof(Node));
        
        // Flowchart: Check if newNode == Null (Memory allocation failure)
        if (newNode == NULL) {
            // print("tidak bisa membuat node")
            printf("ERROR: Tidak bisa membuat node (Gagal alokasi memori).\n");
            
            // Flowchart ends here on failure
            break; 
        }

        // Initialize the new node
        newNode->info = inf;
        newNode->next = NULL; 

        // 6. push(newNode)
        push(newNode); 

        // 7. display(top)
        display(); 
    }

    // Free all allocated memory before ending the program
    Node *current = top;
    Node *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    top = NULL; // Reset top pointer

    printf("\nProgram berakhir (END).\n");
    return 0;
}

// --- Stack Operations ---

// Function to add a node to the top of the stack
void push(Node *newNode) {
    if (top == NULL) {
        // Stack is empty
        top = newNode;
    } else {
        // Make the new node point to the current top
        newNode->next = top;
        // Update top to be the new node
        top = newNode;
    }
    printf("✅ Nilai %d berhasil di-push ke stack.\n", newNode->info);
}

// Function to display all elements in the stack
void display() {
    Node *current = top;
    printf("\n--- Isi Stack (Top -> Bottom) ---\n");
    if (current == NULL) {
        printf("Stack kosong.\n");
        return;
    }
    while (current != NULL) {
        printf("| %d |", current->info);
        if (current == top) {
            printf(" <- TOP\n");
        } else {
            printf("\n");
        }
        current = current->next;
    }
    printf("----------\n");
}