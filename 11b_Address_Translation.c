#include <stdio.h>
int main() 
{
    int pageNumber, offset, logicalAddress;
    int frameNumber;
    int pageTable[20];
    int pageSize, numPages, physicalAddress;
    printf("Enter the number of pages: ");
    scanf("%d", &numPages);
    
    printf("Enter the page size (in bytes): ");
    scanf("%d", &pageSize);
    
    printf("Enter the page table (frame number for each page):\n");
    for (int i = 0; i < numPages; i++) 
    {
        printf("Page %d -> Frame: ", i);
        scanf("%d", &pageTable[i]);
    }
    printf("\nEnter the logical address (in decimal): ");
    scanf("%d", &logicalAddress);
    
    // Calculate page number and offset
    pageNumber = logicalAddress / pageSize;
    offset = logicalAddress % pageSize;
    if (pageNumber >= numPages || pageTable[pageNumber] == -1) 
    {
        printf("\nInvalid logical address or page not present in memory!\n");
    } 
    else 
    {
        frameNumber = pageTable[pageNumber];
        physicalAddress = (frameNumber * pageSize) + offset;
        printf("\n----- Address Translation -----\n");
        printf("Logical Address: %d\n", logicalAddress);
        printf("Page Number: %d\n", pageNumber);
        printf("Offset: %d\n", offset);
        printf("Frame Number (from page table): %d\n", frameNumber);
        printf("Physical Address: %d\n", physicalAddress);
        printf("--------------------------------\n");
    }
    return 0;
}





#SIMPLE

#include <stdio.h>

int main() {
    int numPages, pageSize, logicalAddress;
    printf("Enter number of pages: ");
    scanf("%d", &numPages);
    printf("Enter page size (bytes): ");
    scanf("%d", &pageSize);

    int pageTable[20];
    printf("Enter frame number for each page (-1 if not in memory):\n");
    for (int i = 0; i < numPages; i++) {
        printf("Page %d → ", i);
        scanf("%d", &pageTable[i]);
    }

    printf("\nEnter logical address: ");
    scanf("%d", &logicalAddress);

    int page = logicalAddress / pageSize;
    int offset = logicalAddress % pageSize;

    if (page >= numPages || pageTable[page] == -1)
        printf("\nPage fault or invalid address!\n");
    else {
        int frame = pageTable[page];
        int physical = frame * pageSize + offset;
        printf("\nLogical: %d | Page: %d | Offset: %d\n", logicalAddress, page, offset);
        printf("Frame: %d | Physical Address: %d\n", frame, physical);
    }
    return 0;
}
