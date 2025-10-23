/*
 * In this file, you should implement an application that compares the
 * performance of a dynamic array and a linked list, as described in the
 * README. Don't forget to include your name and @oregonstate.edu email
 * address below.
 *
 * Name:
 * Email:
 */

#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "dynarray.h"
#include "list.h"

#define TEST_DATA_SIZE 1000000

/*
 * This function generates and an array of random integers of size n.
 */
int* generate_random_array(int n) {
  int* arr = malloc(n * sizeof(int));
  int i;

  for (i = 0; i < n; i++) {
    arr[i] = rand();
  }

  return arr;
}

int main(int argc, char const *argv[]) {
  int* test_data = generate_random_array(TEST_DATA_SIZE);

  /*
   * You should write code here to insert the data in test_data into a
   * dynamic array using the dynamic array interface you implemented.  As
   * you're doing this, measure two things:
   *   1. The total amount of time it takes to insert all the data into the
   *      dynamic array.
   *   2. The maximum amount of time it takes to insert any single element into
   *      the dynamic array.
   * To help with this, you can use the C functions time() and difftime()
   * from time.h.  Don't forget to include time.h above!
   */
	/*
   * Dynamic array timing measurements using clock()
   */
  struct dynarray* da = dynarray_create();
  clock_t da_start_total, da_end_total;
  double da_total_time = 0.0;
  double da_max_single_time = 0.0;
  
  da_start_total = clock(); // Start timing total dynamic array insertion
  
  for (int i = 0; i < TEST_DATA_SIZE; i++) {
    clock_t single_start, single_end;
    double single_time;
    
    single_start = clock(); // Start timing single insertion
    dynarray_insert(da, (void*)&test_data[i]);
    single_end = clock(); // End timing single insertion
    
    single_time = ((double)(single_end - single_start)) / CLOCKS_PER_SEC;
    if (single_time > da_max_single_time) {
      da_max_single_time = single_time;
    }
  }
  
  da_end_total = clock(); // End timing total dynamic array insertion
  da_total_time = ((double)(da_end_total - da_start_total)) / CLOCKS_PER_SEC;
  
  printf("Dynamic Array Results:\n");
  printf("  Total insertion time: %.6f seconds\n", da_total_time);
  printf("  Max single insertion time: %.6f seconds\n", da_max_single_time);
  printf("  Final size: %d\n", dynarray_size(da));

   /*
    * You should write code here to insert the data in test_data into a
    * linked list using the linked list interface you implemented.  As
    * you're doing this, measure two things:
    *   1. The total amount of time it takes to insert all the data into the
    *      linked list.
    *   2. The maximum amount of time it takes to insert any single element into
    *      the linked list.
    * Again, you can use the C functions time() and difftime() from time.h to
    * help with this.
    *
    * How do the times associated with the dynamic array compare to the times
    * associated with the linked list?  How does this change if you modify the
    * value of TEST_DATA_SIZE above?
    */

	struct list* ll = list_create();
  clock_t ll_start_total, ll_end_total;
  double ll_total_time = 0.0;
  double ll_max_single_time = 0.0;
  
  ll_start_total = clock(); // Start timing total linked list insertion
  
  for (int i = 0; i < TEST_DATA_SIZE; i++) {
    clock_t single_start, single_end;
    double single_time;
    
    single_start = clock(); // Start timing single insertion
    list_insert(ll, (void*)&test_data[i]);
    single_end = clock(); // End timing single insertion
    
    single_time = ((double)(single_end - single_start)) / CLOCKS_PER_SEC;
    if (single_time > ll_max_single_time) {
      ll_max_single_time = single_time;
    }
  }
  
  ll_end_total = clock(); // End timing total linked list insertion
  ll_total_time = ((double)(ll_end_total - ll_start_total)) / CLOCKS_PER_SEC;
  
  printf("\nLinked List Results:\n");
  printf("  Total insertion time: %.6f seconds\n", ll_total_time);
  printf("  Max single insertion time: %.6f seconds\n", ll_max_single_time);

  /*
   * Performance comparison and analysis
   */
  printf("\nPerformance Comparison:\n");
  printf("  Total time ratio (DA/LL): %.2fx\n", da_total_time / ll_total_time);
  printf("  Max single time ratio (DA/LL): %.2fx\n", da_max_single_time / ll_max_single_time);
  
  /*
   * Clean up
   */
  dynarray_free(da);
  list_free(ll);
  free(test_data);

  return 0;
}
