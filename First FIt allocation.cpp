#include <stdio.h>
int main()
{
	int nb, np, i, j;
	int bsize[20], psize[20], remaining[20];
	printf("Topic: First Fit Memory Allocation\n");
	printf("Compiled By: Binaya Poudel\n\n");
	// Input memory blocks
	printf("Enter number of memory blocks: ");
	scanf("%d", &nb);
	printf("Enter block sizes: ");
	for(i = 0; i < nb; i++)
	{
		scanf("%d", &bsize[i]);
		remaining[i] = bsize[i];	
		// Initially remaining = block size
	}
	// Input processes
	printf("Enter number of processes: ");
	scanf("%d", &np);
	printf("Enter process sizes: ");
	for(i = 0; i < np; i++)
	{
		scanf("%d", &psize[i]);
	}
	// Output table header
	printf("\nProcess No.\tProcess Size\tBlock Size (Before)\tRemaining After Allocation\n");	
	// First Fit allocation
	for(i = 0; i < np; i++)
	{
		int allocated = 0;
		for(j = 0; j < nb; j++)
		{
			if(remaining[j] >= psize[i])
			{
				printf("%d\t\t%d\t\t%d\t\t\t%d\n", i+1, psize[i], remaining[j], remaining[j] - psize[i]);
				remaining[j] -= psize[i];
				allocated = 1;
				break;
			}
		}
		if(!allocated)
		{
			printf("%d\t\t%d\t\tNot Allocated\n", i+1, psize[i]);
		}
	}
	return 0;
}

