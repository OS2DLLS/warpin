#include <cppbase/bs_base.h>
#include <cppbase/bs_list.h>
#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <wiarchive/wiarchive.h>
int main(){printf("Arc=%zu Pack=%zu File=%zu Ext=%zu\n", sizeof(WIArcHeader), sizeof(WIPackHeader), sizeof(WIFileHeader), sizeof(WIArcExtHeader4)); printf("lExtended off=%zu\n", offsetof(WIArcHeader,lExtended)); return 0;}
