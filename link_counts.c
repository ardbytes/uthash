#include "src/uthash.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  int count;
  char link[255];
  UT_hash_handle hh;
} url_ht;

url_ht *urls = NULL;

url_ht* find(char *link){
  if (urls != NULL){
    unsigned hashv;
    HASH_FUNCTION(link, strlen(link), hashv);
    unsigned bkt = ((hashv) & ((urls->hh.tbl->num_buckets) - 1U));
    UT_hash_bucket hb = urls->hh.tbl->buckets[bkt];
    UT_hash_handle *ih = hb.hh_head;
    while (ih != NULL){
      if (strcmp((char*)ih->key, link) == 0){
        return ((url_ht*)((char*)ih - urls->hh.tbl->hho));
      } else {
        ih = ih->hh_next;
      }
    }
  }
  return NULL;
}

void inc_counter(char *link) {
  url_ht *new_url;
  /*HASH_FIND(hh, urls, link, strlen(link), new_url);*/
  new_url = find(link);
  if (new_url == NULL){
    new_url = malloc(sizeof(url_ht));
    strcpy(new_url->link, link);
    new_url->count = 0;
    HASH_ADD(hh, urls, link, strlen(link), new_url);
  }
  new_url->count++;
}

int get_count(char *link){
  url_ht *url;
  /*HASH_FIND(hh, urls, link, strlen(link), url);*/
  url = find(link);
  if (url == NULL){
    return 0;
  } else {
    return url->count;
  }
}

int main(){
  char link1[] = "google";
  inc_counter(link1);
  inc_counter(link1);
  inc_counter(link1);
  inc_counter(link1);
  printf("%d\n", get_count(link1));
  return 0;
}
