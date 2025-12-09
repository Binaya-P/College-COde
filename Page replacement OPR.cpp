#include <stdio.h>
int main() 
{
	int n, f, pages[50], frames[10];
	int i, j, k, m, found, pageFaults = 0, pageHits = 0, replaceIndex, farthest, pos;
	printf("Topic: Optimal Page Replacement Algorithm\n");
	printf("Compiled By: Binaya Poudel\n\n");
	// Take number of pages
	printf("Enter number of pages: ");
	scanf("%d", &n);
	// Take reference string
	printf("Enter reference string: ");
	for (i = 0; i < n; i++)
		scanf("%d", &pages[i]);
	// Take frame size
	printf("Enter frame size: ");
	scanf("%d", &f);
	// Initialize frames
	for (i = 0; i < f; i++)
		frames[i] = -1;
	printf("\n");
	// Process each page
	for (i = 0; i < n; i++) 
	{
		found = 0;
		// Check if page is already in memory
		for (j = 0; j < f; j++) 
		{
			if (frames[j] == pages[i]) 
			{
				pageHits++;
				found = 1;
				break;
			}
		}
		// If not found, replace using Optimal strategy
		if (!found) 
		{
			// If there is an empty frame
			for (j = 0; j < f; j++) 
			{
				if (frames[j] == -1) 
				{
					frames[j] = pages[i];
					pageFaults++;
					found = 1;
					break;
				}
			}
			// If no empty frame, find the optimal page to replace
			if (!found) 
			{
				farthest = -1;
				replaceIndex = -1;
				// For each frame, find the next use of its page
				for (j = 0; j < f; j++) 
				{
					pos = -1;
					for (m = i + 1; m < n; m++) 
					{
						if (frames[j] == pages[m]) 
						{
							pos = m;
							break;
						}
					}
					// If page not used again, replace immediately
					if (pos == -1) 
					{
						replaceIndex = j;
						break;
					}
					// Track page with farthest next use
					if (pos > farthest) 
					{
						farthest = pos;
						replaceIndex = j;
					}
				}
				// Replace the chosen page
				frames[replaceIndex] = pages[i];
				pageFaults++;
			}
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
		// Show hit or fault
		if (found && j < f && frames[j] == pages[i])
			printf(" | Hit\n");
		else
			printf(" | Fault\n");
	}
	// Final result
	printf("\nTotal Page Faults: %d\n", pageFaults);
	printf("Total Page Hits: %d\n", pageHits);
	return 0;
}

