#include <stdio.h>
int main() 
{
	int n, f, pages[50], frames[10], time[10];
	int i, j, k, found, pageFaults = 0, pageHits = 0, least, counter = 0;
	printf("Topic: LRU Page Replacement Algorithm\n");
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
	// Initialize frames and time array
	for (i = 0; i < f; i++) 
	{
		frames[i] = -1;
		time[i] = 0;
	}
	printf("\n");
	// Process each page
	for (i = 0; i < n; i++) 
	{
		found = 0;
		// Check if page is already present
		for (j = 0; j < f; j++) 
		{
			if (frames[j] == pages[i]) 
			{
				counter++;
				time[j] = counter;	// Update last used time
				pageHits++;
				found = 1;
				break;
			}
		}
		// If not found, replace using LRU
		if (!found) 
		{
			// If there is an empty frame
			for (j = 0; j < f; j++) 
			{
				if (frames[j] == -1) 
				{
					counter++;
					frames[j] = pages[i];
					time[j] = counter;
					pageFaults++;
					found = 1;
					break;
				}
			}
			// If no empty frame, replace the least recently used
			if (!found) 
			{
				least = 0;
				for (j = 1; j < f; j++) 
				{
					if (time[j] < time[least])
						least = j;
				}
				counter++;
				frames[least] = pages[i];
				time[least] = counter;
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
		if (found && frames[j] == pages[i] && time[j] == counter && pageHits > 0)
			printf(" | Hit\n");
		else if (found && pageHits > 0 && frames[j] == pages[i])
			printf(" | Hit\n");
		else
			printf(" | Fault\n");
	}
	// Final result
	printf("\nTotal Page Faults: %d\n", pageFaults);
	printf("Total Page Hits: %d\n", pageHits);
	return 0;
}

