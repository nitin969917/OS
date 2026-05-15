#include <stdio.h>

/* 
===========================================================================
Q10 (Set A): Paging (Single Level)
===========================================================================
*/
void solveSetA() {
    printf("\n--- Set A: Paging (4KB Page Size) ---\n");
    // Page Table: index is Page Number, value is Frame Number
    int pageTable[] = {3, 1, 4, 2}; 
    unsigned int v_addrs[] = {0x1A3F, 0x2B10};
    int pageSize = 4096; // 4KB

    for(int i = 0; i < 2; i++) {
        unsigned int v_addr = v_addrs[i];
        
        // Page Number = address / PageSize
        int pageNum = v_addr / pageSize;
        // Offset = address % PageSize
        int offset = v_addr % pageSize;
        
        int frameNum = pageTable[pageNum];
        // Physical Address = (Frame * PageSize) + Offset
        unsigned int p_addr = (frameNum * pageSize) + offset;

        printf("Virtual: 0x%04X -> Page: %d, Offset: 0x%X -> Physical: 0x%04X\n", 
                v_addr, pageNum, offset, p_addr);
    }
}

/* 
===========================================================================
Q10 (Set B): Segmentation
===========================================================================
*/
struct Segment {
    int base;
    int limit;
    char *name;
};

void solveSetB() {
    printf("\n--- Set B: Segmentation ---\n");
    struct Segment segs[] = {
        {1000, 400, "Code"},
        {2000, 500, "Data"},
        {3000, 300, "Stack"}
    };

    int req_seg[] = {0, 1, 2};
    int req_off[] = {200, 600, 150};

    for(int i = 0; i < 3; i++) {
        int s = req_seg[i];
        int o = req_off[i];

        printf("Request (Seg %d, Offset %d): ", s, o);
        if(o < segs[s].limit) {
            int p_addr = segs[s].base + o;
            printf("Physical Address: %d\n", p_addr);
        } else {
            printf("Segmentation fault (Offset %d >= Limit %d)\n", o, segs[s].limit);
        }
    }
}

/* 
===========================================================================
Q10 (Set C): Two-Level Paging
===========================================================================
*/
void solveSetC() {
    printf("\n--- Set C: Two-Level Paging ---\n");
    unsigned int v_addr = 0x00403004;
    
    // Extracting bits as per problem: L1 (10 bits), L2 (10 bits), Offset (12 bits)
    unsigned int l1_idx = (v_addr >> 22) & 0x3FF;
    unsigned int l2_idx = (v_addr >> 12) & 0x3FF;
    unsigned int offset = v_addr & 0xFFF;

    // Provided Data: L1[1] -> Base 5000; L2_Table_at_5000[3] -> Frame 7
    // This is simulated here with simple variables for the exam
    int l1_table_entry_1 = 5000;
    int l2_table_at_5000_entry_3 = 7; 

    printf("Virtual Address: 0x%08X\n", v_addr);
    printf("Step 1: L1 Index = %u\n", l1_idx);
    printf("Step 2: L2 Index = %u\n", l2_idx);
    printf("Step 3: Offset = %u\n", offset);
    
    // Physical address calculation
    unsigned int p_addr = (l2_table_at_5000_entry_3 * 4096) + offset;
    printf("Result: Physical Address = %u * 4096 + %u = %u\n", 
            l2_table_at_5000_entry_3, offset, p_addr);
}

int main() {
    solveSetA();
    solveSetB();
    solveSetC();
    return 0;
}

/*
===========================================================================
HOW TO RUN THIS FILE:
1. Save as 'memory_mgmt.c'.
2. Compile:
   gcc memory_mgmt.c -o mem
3. Run:
   ./mem

EXAM FORMULAS TO REMEMBER:
- Paging: Page Number = Address / Page Size | Offset = Address % Page Size
- Segmentation: Physical Address = Base + Offset (if Offset < Limit)
- Hex Output: Use printf("0x%X") to show addresses in hexadecimal.
===========================================================================
*/