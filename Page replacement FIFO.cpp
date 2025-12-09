#include <stdio.h>
int main() 
{
	printf("Topic: FIFO Page Replacement Algorithm\n");
	printf("Compiled By: Binaya Poudel\n\n");
	int n, f, pages[50], frames[10], count = 0, pageFaults = 0, pageHits = 0;
	int i, j, k, found, index = 0;
	// Take number of pages
	printf("Enter number of pages: ");
	scanf("%d", &n);
	// Take reference string (space separated)
	printf("Enter reference string: ");
	for (i = 0; i < n; i++) 
		scanf("%d", &pages[i]);
	// Take frame size
	printf("Enter frame size: ");
	scanf("%d", &f);
	// Initialize all frames to empty
	for (i = 0; i < f; i++)
		frames[i] = -1;
	printf("\n");
	// Process each page
	for (i = 0; i < n; i++) 
	{
		found = 0;
		// Check if page already present (Hit)
		for (j = 0; j < f; j++) 
		{
			if (frames[j] == pages[i]) 
			{
				found = 1;
				pageHits++;
				break;
			}
		}
		// If not found then replace using FIFO (Fault)
		if (!found) 
		{
			frames[index] = pages[i];	// Replace oldest page
			index = (index + 1) % f;	// Circular index for FIFO
			pageFaults++;
		}
		// Display current frame content
		printf("Step %2d: ", i + 1);
		for (k = 0; k < f; k++) 
		{
			if (frames[k] != -1)
				printf("%d ", frames[k]);
			else
				printf("- ");
		}
		// Show if hit or fault
		if (found)
			printf(" | Hit\n");
		else
			printf(" | Fault\n");
	}
	// Final result
	printf("\nTotal Page Faults: %d\n", pageFaults);
	printf("Total Page Hits: %d\n", pageHits);
	return 0;
}
