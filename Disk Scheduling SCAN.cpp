#include <stdio.h>
#include <stdlib.h>
// Function to calculate the seek time using SCAN disk scheduling and show the path
int calculateSeekTime(int request[], int n, int total_cylinders, int current_position, int previous_position) 
{
	int seek_time = 0;
	int i, j;
	int left[100], right[100];
	int left_count = 0, right_count = 0;
	// Determine the direction based on current and previous positions
	int direction = (current_position > previous_position) ? 1 : 0;
	// Divide the requests into left and right of the current head position
	for (i = 0; i < n; i++) 
	{
		if (request[i] < current_position)
			left[left_count++] = request[i];
		else
			right[right_count++] = request[i];
	}
	// Sort the left requests in descending order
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
	// Sort the right requests in ascending order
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
	// Print the path of head movements
	printf("\nPath of the head movements: %d", current_position);
	// If the head is moving towards the lower end
	if (direction == 0) 
	{
		// Move towards the lowest cylinder (0)
		for (i = left_count - 1; i >= 0; i--) 
		{
			seek_time += abs(current_position - left[i]);
			current_position = left[i];
			printf(" -> %d", current_position);
		}
		// Then reverse and move towards the highest cylinder
		seek_time += abs(current_position - 0);
		current_position = 0;
		printf(" -> %d", current_position);

		for (i = 0; i < right_count; i++) 
		{
			seek_time += abs(current_position - right[i]);
			current_position = right[i];
			printf(" -> %d", current_position);
		}
	}
	// If the head is moving towards the higher end
	else 
	{
		// Move towards the highest cylinder
		for (i = 0; i < right_count; i++) 
		{
			seek_time += abs(current_position - right[i]);
			current_position = right[i];
			printf(" -> %d", current_position);
		}
		// Then reverse and move towards the lowest cylinder (0)
		seek_time += abs(current_position - (total_cylinders - 1));
		current_position = total_cylinders - 1;
		printf(" -> %d", current_position);
		for (i = left_count - 1; i >= 0; i--) 
		{
			seek_time += abs(current_position - left[i]);
			current_position = left[i];
			printf(" -> %d", current_position);
		}
	}
	printf("\n");
	return seek_time;
}
int main() 
{
	int total_cylinders, current_position, previous_position, num_requests;
	printf("Topic: SCAN Disk Scheduling\n");
	printf("Compiled By: Binaya Poudel\n\n");
	// Input total number of cylinders, current position, previous position, and number of requests
	printf("Enter total number of cylinders: ");
	scanf("%d", &total_cylinders);
	printf("Enter the previous position of the I/O read/write head: ");
	scanf("%d", &previous_position);
	printf("Enter the current position of the I/O read/write head: ");
	scanf("%d", &current_position);
	printf("Enter the number of pending requests: ");
	scanf("%d", &num_requests);
	int requests[num_requests];
	printf("Enter the positions of the pending requests:\n");
	for (int i = 0; i < num_requests; i++) 
	{
		scanf("%d", &requests[i]);
	}
	// Calculate the seek time using SCAN algorithm and show the path
	int total_seek_time = calculateSeekTime(requests, num_requests, total_cylinders, current_position, previous_position);
	// Output the result
	printf("\nTotal Seek Time: %d\n", total_seek_time);
	return 0;
}

