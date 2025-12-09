#include <stdio.h>
#include <stdlib.h>
// Function to calculate the seek time using FCFS and show the path
int calculateSeekTime(int request[], int n, int current_position) 
{
	int seek_time = 0;
	printf("\nPath of the head movements: %d", current_position);	// Starting point
	// Calculate the seek time for each request and show the path
	for (int i = 0; i < n; i++) 
	{
		seek_time += abs(request[i] - current_position);
		current_position = request[i];	// Move the head to the current request position
		printf(" -> %d", current_position);	// Display the head path
	}
	printf("\n");	// End of path
	return seek_time;
}
int main() 
{
	int total_cylinders, current_position, num_requests;
	printf("Topic: FCFS Disk Scheduling\n");
	printf("Compiled By: Binaya Poudel\n\n");
	// Input total number of cylinders, current position, and number of requests
	printf("Enter total number of cylinders: ");
	scanf("%d", &total_cylinders);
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
	// Calculate the seek time using FCFS algorithm and show the path
	int total_seek_time = calculateSeekTime(requests, num_requests, current_position);
	// Output the result
	printf("\nTotal Seek Time: %d\n", total_seek_time);
	return 0;
}

