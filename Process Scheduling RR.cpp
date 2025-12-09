#include <stdio.h>
#include <string.h>
static void place_number(char *line, int pos, int value)
{
	char buf[32];
	int i, L;
	sprintf(buf, "%d", value);
	L = (int)strlen(buf);
	int start = pos - (L - 1);
	if(start < 0) start = 0;
	for(i = 0; i < L; i++)
	{
		line[start + i] = buf[i];
	}
}
int main(void)
{
	printf("Topic: Process Scheduling : Round-Robin\n");
	printf("Compiled By: Binaya Poudel\n\n");
	int n, i, j, tq;
	float avgTAT = 0.0f, avgWT = 0.0f;
	printf("Enter number of Processes: ");
	scanf("%d", &n);
	char name[n][16];
	int bt[n], rt[n], tat[n], wt[n], ct[n], at[n];
	printf("Enter name of each process:\n");
	for(i = 0; i < n; i++)
	{
		scanf("%15s", name[i]);
	}
	printf("Enter burst time of each process:\n");
	for(i = 0; i < n; i++)
	{
		scanf("%d", &bt[i]);
		rt[i] = bt[i];
		at[i] = 0; // all arrive at 0
	}
	printf("Enter Time Quantum: ");
	scanf("%d", &tq);
	// Record slices for Gantt chart
	int execOrder[256], execLen[256], k = 0;
	// Round Robin simulation
	int time = 0, remain = n;
	while(remain != 0)
	{
		for(i = 0; i < n; i++)
		{
			if(rt[i] <= 0) continue;

			int execTime = (rt[i] > tq) ? tq : rt[i];
			rt[i] -= execTime;
			time += execTime;

			execOrder[k] = i;
			execLen[k] = execTime;
			k++;

			if(rt[i] == 0)
			{
				ct[i] = time;
				remain--;
			}
		}
	}
	printf("\nGantt Chart:\n");
	// Top bar (visual only)
	for(i = 0; i < k; i++)
	{
		for(j = 0; j < execLen[i]; j++) printf("--");
		printf(" "); // small gap between blocks
	}
	printf("\n");
	// Names row (centered)
	for(i = 0; i < k; i++)
	{
		int blockWidth = execLen[i] * 2; // two chars per unit
		int nameLen = (int)strlen(name[execOrder[i]]);
		int leftPad = (blockWidth - nameLen) / 2;
		int rightPad = blockWidth - nameLen - leftPad;

		printf("|");
		for(j = 0; j < leftPad; j++) printf(" ");
		printf("%s", name[execOrder[i]]);
		for(j = 0; j < rightPad; j++) printf(" ");
	}
	printf("|\n");
	// Bottom bar (visual only)
	for(i = 0; i < k; i++)
	{
		for(j = 0; j < execLen[i]; j++) printf("--");
		printf(" ");
	}
	printf("\n");
	int totalBlockCols = 0;
	for(i = 0; i < k; i++) totalBlockCols += execLen[i] * 2;
	int totalCols = (k + 1) + totalBlockCols; // includes every '|' column
	char line[4096];
	int L = (totalCols < (int)sizeof(line)-1) ? totalCols : ((int)sizeof(line)-1);
	for(i = 0; i < L; i++) line[i] = ' ';
	line[L] = '\0';
	place_number(line, 0, 0);

	int cumWidth = 0; 
	int curTime = 0;
	for(i = 0; i < k; i++)
	{
		cumWidth += execLen[i] * 2; // add this block's width
		curTime  += execLen[i];
		int barCol = (i + 1) + cumWidth;
		if(barCol >= L) barCol = L - 1; // safety
		place_number(line, barCol, curTime);
	}
	// Print the timeline line
	printf("%s\n", line);
	for(i = 0; i < n; i++)
	{
		tat[i] = ct[i] - at[i];
		wt[i] = tat[i] - bt[i];
		avgTAT += tat[i];
		avgWT += wt[i];
	}
	avgTAT /= n;
	avgWT  /= n;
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

