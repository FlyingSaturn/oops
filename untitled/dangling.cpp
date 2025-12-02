#include <iostream>

// This function creates a variable on its OWN stack frame
int& createGhost() {
    int localVariable = 9999;
    std::cout << "Created local at: " << &localVariable << std::endl;
    return localVariable; // RETURNING A REFERENCE TO A CORPSE
}

void overwriteStack() {
    // This function just exists to overwrite the old stack memory
    int eraser = 0xDEAD; // Hex for 57005
    std::cout << "Eraser is at: " << &eraser << std::endl;
}

int main() {
    std::cout << "--- Step 1: Get the Reference ---\n";
    int& ref = createGhost();

    // AT THIS POINT: 'ref' is holding the address of a variable that is technically "dead".
    // The memory address still exists (RAM doesn't vanish), but it's marked as free.

    std::cout << "--- Step 2: Look at the Ghost ---\n";
    std::cout << "Ref value is currently: " << ref << std::endl; // Might still say 9999 (lucky)

    std::cout << "--- Step 3: Call another function ---\n";
    overwriteStack();

    std::cout << "--- Step 4: Look again ---\n";
    std::cout << "Ref value is now: " << ref << std::endl; // Watch this change!

    return 0;
}
