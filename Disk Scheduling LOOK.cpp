#include <stdio.h>
#include <stdlib.h>
// Function to calculate seek time using LOOK disk scheduling
int calculateSeekTime(int request[], int n, int current_position, int previous_position) 
{
	int seek_time = 0;
	int i, j;
	int left[100], right[100];
	int left_count = 0, right_count = 0;
	// Determine direction: 1 = right, 0 = left
	int direction = (current_position > previous_position) ? 1 : 0;
	// Divide requests into left and right of current head
	for (i = 0; i < n; i++) 
	{
		if (request[i] < current_position)
		{
			left[left_count++] = request[i];
		}
		else
		{
			right[right_count++] = request[i];
		}
	}
	// Sort left side (descending order)
	for (i = 0; i < left_count - 1; i++) 
	{
		for (j = 0; j < left_count - i - 1; j++) 
		{
			if (left[j] < left[j + 1]) 
			{
				int temp = left[j];
				left[j] = left[j + 1];
				left[j + 1] = temp;
			}
		}
	}
	// Sort right side (ascending order)
	for (i = 0; i < right_count - 1; i++) 
	{
		for (j = 0; j < right_count - i - 1; j++) 
		{
			if (right[j] > right[j + 1]) 
			{
				int temp = right[j];
				right[j] = right[j + 1];
				right[j + 1] = temp;
			}
		}
	}
	// Print head movement path
	printf("Path of head movements: %d ", current_position);
	if (direction == 0) 
	{  
		// Move left first
		for (i = left_count - 1; i >= 0; i--) 
		{
			seek_time += abs(current_position - left[i]);
			current_position = left[i];
			printf("-> %d ", current_position);
		}

		// Then move right
		for (i = 0; i < right_count; i++) 
		{
			seek_time += abs(current_position - right[i]);
			current_position = right[i];
			printf("-> %d ", current_position);
		}
	} 
	else 
	{  
		// Move right first
		for (i = 0; i < right_count; i++) 
		{
			seek_time += abs(current_position - right[i]);
			current_position = right[i];
			printf("-> %d ", current_position);
		}

		// Then move left
		for (i = left_count - 1; i >= 0; i--) 
		{
			seek_time += abs(current_position - left[i]);
			current_position = left[i];
			printf("-> %d ", current_position);
		}
	}
	printf("\n");
	return seek_time;
}
int main() 
{
	int current_position, previous_position, num_requests, total_cylinders;
	printf("Topic: LOOK Disk Scheduling\n");
	printf("Compiled By: Binaya Poudel\n\n");
	printf("Enter total number of cylinders: ");
	scanf("%d", &total_cylinders);
	// Input previous head position
	printf("Enter previous head position: ");
	scanf("%d", &previous_position);
	// Input current head position
	printf("Enter current head position: ");
	scanf("%d", &current_position);
	// Input number of requests
	printf("Enter number of pending requests: ");
	scanf("%d", &num_requests);
	// Array to store request queue
	int requests[num_requests];
	printf("Enter request queue:\n");
	for (int i = 0; i < num_requests; i++) 
	{
		scanf("%d", &requests[i]);
	}
	// Call function to calculate seek time
	int total_seek_time = calculateSeekTime(requests, num_requests, current_position, previous_position);
	// Output total seek time
	printf("\nTotal Seek Time: %d\n", total_seek_time);
	return 0;
}

