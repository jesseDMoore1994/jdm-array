#ifndef JDM_ARRAY_H
#define JDM_ARRAY_H

#include <jdm-alloc.h>
#include <jdm-defs.h>

// The primary array structure. This is an opaque type, and its internal
// details are hidden from the user. The user interacts with the array through
// the provided functions.
typedef struct jdm_array_t jdm_array_t;
typedef struct {
  jdm_alloc_t *alloc; // allocator to use for memeory
  sz capacity;        // number of elements in array
  sz element_size;    // defaults to size of pointer
  f32 exp_factor; // how much to grow the memory by if supported by allocator
} jdm_array_config_t;

typedef void (*jdm_array_print_elem_func_t)(u8 *elem, sz idx);
typedef int (*jdm_array_compare_func_t)(const pointer a, const pointer b);
typedef void (*jdm_array_map_func_t)(u8 *elem);
typedef void (*jdm_array_reduce_func_t)(const u8 *elem, u8 *acc);
typedef b8 (*jdm_array_predicate_func_t)(const u8 *elem);
typedef void (*jdm_array_destroy_elem_func_t)(u8 *elem);

jdm_array_t *jdm_array_create(const jdm_array_config_t cfg);
void jdm_array_destroy(jdm_array_t *arr);
void jdm_array_destroy_all(jdm_array_t *arr, jdm_array_destroy_elem_func_t f);
void jdm_array_print(const jdm_array_t *arr, const sz elem_size,
                     jdm_array_print_elem_func_t print_elem);
jdm_status_t jdm_array_add(jdm_array_t *arr, const u8 *elem);
jdm_status_t jdm_array_add_at(jdm_array_t *arr, const u8 *elem, const sz idx);
jdm_status_t jdm_array_replace_at(jdm_array_t *arr, const u8 *elem,
                                  const sz idx);
jdm_status_t jdm_array_swap_at(jdm_array_t *arr, const sz idx1,
                               const sz idx2);
jdm_status_t jdm_array_remove(jdm_array_t *arr, const u8 *elem);
jdm_status_t jdm_array_remove_at(jdm_array_t *arr, const sz idx,
                                 u8 *out_elem);
jdm_status_t jdm_array_remove_last(jdm_array_t *arr, u8 *out_elem);
jdm_status_t jdm_array_remove_all(jdm_array_t *arr);
jdm_status_t jdm_array_get_at(const jdm_array_t *arr, const sz idx,
                              u8 *out_elem);
jdm_status_t jdm_array_get_last(const jdm_array_t *arr, u8 *out_elem);
jdm_status_t jdm_array_peek(const jdm_array_t *arr, const sz idx,
                            u8 **out_elem);
jdm_status_t jdm_array_index_of(const jdm_array_t *arr, const u8 *elem,
                                sz *out_idx);
jdm_status_t jdm_array_subarray(const jdm_array_t *arr, const sz start_idx,
                                const sz end_idx, jdm_array_t **out_subarray);
jdm_status_t jdm_array_copy(const jdm_array_t *arr, jdm_array_t **out_copy);
jdm_status_t jdm_array_reverse(jdm_array_t *arr);
jdm_status_t jdm_array_trim_capacity(jdm_array_t *arr);
jdm_status_t jdm_array_sort(jdm_array_t *arr, jdm_array_compare_func_t compare);
jdm_status_t jdm_array_map(jdm_array_t *arr, jdm_array_map_func_t map_func);
jdm_status_t jdm_array_reduce(const jdm_array_t *arr,
                              jdm_array_reduce_func_t reduce_func, u8 *acc);
jdm_status_t jdm_array_filter(jdm_array_t *arr,
                              jdm_array_predicate_func_t predicate_func);
jdm_status_t jdm_array_copy_filter(const jdm_array_t *arr,
                                   jdm_array_predicate_func_t predicate_func,
                                   jdm_array_t **out_filtered);
sz jdm_array_count_of(const jdm_array_t *arr, const u8 *elem);
sz jdm_array_element_size(const jdm_array_t *arr);
sz jdm_array_size(const jdm_array_t *arr);
sz jdm_array_capacity(const jdm_array_t *arr);

// iter for jdm_array_t and its associated functions
typedef struct {
  jdm_array_t *arr;
  sz current_idx;
  b8 last_removed;
} jdm_array_iter_t;

jdm_array_iter_t jdm_array_iter_create(jdm_array_t *arr);
jdm_status_t jdm_array_iter_next(jdm_array_iter_t *it, u8 **elem);
jdm_status_t jdm_array_iter_remove(jdm_array_iter_t *it, u8 *out_elem);
jdm_status_t jdm_array_iter_add(jdm_array_iter_t *it, u8 *elem);
jdm_status_t jdm_array_iter_replace(jdm_array_iter_t *it, u8 *elem);
jdm_status_t jdm_array_iter_peek(jdm_array_iter_t *it, u8 **elem);
jdm_status_t jdm_array_iter_reset(jdm_array_iter_t *it);
sz jdm_array_iter_index(const jdm_array_iter_t *it);

// Zip iter for jdm_array_t and its associated functions
typedef struct {
  jdm_array_t *arr1;
  jdm_array_t *arr2;
  sz current_idx;
  b8 last_removed;
} jdm_array_zip_iter_t;

jdm_array_zip_iter_t jdm_array_zip_iter_create(jdm_array_t *arr1,
                                                       jdm_array_t *arr2);
jdm_status_t jdm_array_zip_iter_next(jdm_array_zip_iter_t *it,
                                         u8 **elem1, u8 **elem2);
jdm_status_t jdm_array_zip_iter_remove(jdm_array_zip_iter_t *it,
                                           u8 *out_elem1, u8 *out_elem2);
jdm_status_t jdm_array_zip_iter_add(jdm_array_zip_iter_t *it, u8 *elem1,
                                        u8 *elem2);
jdm_status_t jdm_array_zip_iter_replace(jdm_array_zip_iter_t *it,
                                            u8 *elem1, u8 *elem2);
jdm_status_t jdm_array_zip_iter_peek(jdm_array_zip_iter_t *it,
                                         u8 **elem1, u8 **elem2);
jdm_status_t jdm_array_zip_iter_reset(jdm_array_zip_iter_t *it);
sz jdm_array_zip_iter_index(const jdm_array_zip_iter_t *it);

#endif // JDM_ARRAY_H
