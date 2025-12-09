#include <stdio.h>
#include <string.h>
int main()
{
	printf("Topic: Process Scheduling : Shortest-Job-First\n");
	printf("Compiled By: Binaya Poudel\n\n");
	int n, i, j, pos, temp;
	float avgTAT = 0, avgWT = 0;
	printf("Enter number of Processes: ");
	scanf("%d", &n);
	char name[n][10];
	int bt[n], tat[n], wt[n], ct[n], at[n], completed[n];
	// Input process names
	printf("Enter name of each process:\n");
	for(i = 0; i < n; i++)
	{
		scanf("%s", name[i]);
	}
	// Input burst times
	printf("Enter burst time of each process:\n");
	for(i = 0; i < n; i++)
	{
		scanf("%d", &bt[i]);
		at[i] = 0; // Assume all arrival times = 0
		completed[i] = 0;
	}
	// Sort processes by Burst Time (since AT=0, only BT matters)
	for(i = 0; i < n-1; i++)
	{
		pos = i;
		for(j = i+1; j < n; j++)
		{
			if(bt[j] < bt[pos])
				pos = j;
		}
		// Swap burst time
		temp = bt[i];
		bt[i] = bt[pos];
		bt[pos] = temp;
		// Swap names
		char tname[10];
		strcpy(tname, name[i]);
		strcpy(name[i], name[pos]);
		strcpy(name[pos], tname);
	}
	// Completion time
	ct[0] = bt[0];
	for(i = 1; i < n; i++)
		ct[i] = ct[i-1] + bt[i];
	// TAT and WT
	for(i = 0; i < n; i++)
	{
		tat[i] = ct[i] - at[i];
		wt[i] = tat[i] - bt[i];
		avgTAT += tat[i];
		avgWT += wt[i];
	}
	avgTAT /= n;
	avgWT /= n;
	// Gantt Chart
	printf("\nGantt Chart:\n");
	printf(" ");
	for(i = 0; i < n; i++)
	{
		for(j = 0; j < bt[i]; j++)
			printf("--");
		printf(" ");
	}
	printf("\n|");
	for(i = 0; i < n; i++)
	{
		for(j = 0; j < bt[i]-1; j++)
			printf(" ");
		printf("%s", name[i]);
		for(j = 0; j < bt[i]-1; j++)
			printf(" ");
		printf("|");
	}
	printf("\n ");
	for(i = 0; i < n; i++)
	{
		for(j = 0; j < bt[i]; j++)
			printf("--");
		printf(" ");
	}
	// Print timeline properly aligned
	printf("\n0");
	for(i = 0; i < n; i++)
	{
	    int width = bt[i] * 2; // Width of the process block
	    int num_digits = (ct[i] >= 10) ? 2 : 1; // Digits in completion time
	
	    for(j = 0; j < width - num_digits; j++)
	        printf(" ");  // Fill spaces before the number
	
	    printf("%d", ct[i]);
	}
	printf("\n");
	// Table
	printf("\nProcess\tBT\tCT\tTurnaround Time\tWaiting Time\n");
	for(i = 0; i < n; i++)
	{
		printf("%s\t%d\t%d\t%d-%d=%d\t\t%d-%d=%d\n",
			name[i], bt[i], ct[i],
			ct[i], at[i], tat[i],
			tat[i], bt[i], wt[i]);
	}
	printf("\nAverage Turnaround Time: %.2f\n", avgTAT);
	printf("Average Waiting Time: %.2f\n", avgWT);
	return 0;
}

