#include <stdio.h>
#include <stdbool.h>5
#define MAX_PROCESSES 5
#define MAX_RESOURCES 4
// Function to print a matrix
void printMatrix(int matrix[MAX_PROCESSES][MAX_RESOURCES], int processes, int resources, const char* name) 
{
	printf("\n%s Matrix:\n", name);
	for (int i = 0; i < processes; i++) 
	{
		for (int j = 0; j < resources; j++) 
		{
			printf("%d ", matrix[i][j]);
		}
		printf("\n");
	}
}
// Function to print available resources
void printAvailable(int available[], int resources) 
{
	printf("\nAvailable Resources: ");
	for (int i = 0; i < resources; i++) 
	{
		printf("%d ", available[i]);
	}
	printf("\n");
}
// Function to check if system is in safe state
bool isSafeState(int processes, int resources, int available[], int allocation[][MAX_RESOURCES], int max[][MAX_RESOURCES], int need[][MAX_RESOURCES]) 
{
	int work[MAX_RESOURCES], finish[MAX_PROCESSES] = {0};
	int safeSequence[MAX_PROCESSES];
	int count = 0;
	// Initialize work array with available resources
	for (int i = 0; i < resources; i++) 
	{
		work[i] = available[i];
	}
	// Try to find safe sequence
	while (count < processes) 
	{
		bool found = false;
		for (int p = 0; p < processes; p++) 
		{
			if (!finish[p]) 
			{
				// Check if process p can be allocated
				bool canAllocate = true;
				for (int r = 0; r < resources; r++) 
				{
					if (need[p][r] > work[r]) 
					{
						canAllocate = false;
						break;
					}
				}
				// If yes, simulate allocation
				if (canAllocate) 
				{
					for (int r = 0; r < resources; r++) 
					{
						work[r] += allocation[p][r];
					}

					safeSequence[count++] = p;
					finish[p] = 1;
					found = true;
				}
			}
		}
		// If no process can be allocated, unsafe state
		if (!found) 
		{
			return false;
		}
	}
	// Print safe sequence
	printf("Safe Sequence: ");
	for (int i = 0; i < processes; i++) 
	{
		printf("P%d ", safeSequence[i]);
	}
	printf("\n");

	return true;
}
int main() 
{
	int processes, resources;
	printf("Topic: Bankers' Algorithm\n");
	printf("Compiled By: Binaya Poudel\n\n");
	// Input number of processes and resources
	printf("Enter number of processes: ");
	scanf("%d", &processes);
	printf("Enter number of resources: ");
	scanf("%d", &resources);
	int available[MAX_RESOURCES], allocation[MAX_PROCESSES][MAX_RESOURCES], max[MAX_PROCESSES][MAX_RESOURCES], need[MAX_PROCESSES][MAX_RESOURCES];
	// Input available resources
	printf("Enter available resources: ");
	for (int i = 0; i < resources; i++) 
	{
		scanf("%d", &available[i]);
	}
	// Input allocation matrix
	printf("Enter allocation matrix:\n");
	for (int i = 0; i < processes; i++) 
	{
		for (int j = 0; j < resources; j++) 
		{
			scanf("%d", &allocation[i][j]);
		}
	}
	// Input maximum demand matrix
	printf("Enter maximum demand matrix:\n");
	for (int i = 0; i < processes; i++) 
	{
		for (int j = 0; j < resources; j++) 
		{
			scanf("%d", &max[i][j]);
		}
	}
	// Calculate need matrix
	for (int i = 0; i < processes; i++) 
	{
		for (int j = 0; j < resources; j++) 
		{
			need[i][j] = max[i][j] - allocation[i][j];
		}
	}
	// Print system state
	printAvailable(available, resources);
	printMatrix(allocation, processes, resources, "Allocation");
	printMatrix(max, processes, resources, "Max");
	printMatrix(need, processes, resources, "Need");
	// Check if system is in safe state
	if (isSafeState(processes, resources, available, allocation, max, need)) 
	{
		printf("The system is in a safe state.\n");
	} 
	else 
	{
		printf("The system is not in a safe state.\n");
	}
	return 0;
}
