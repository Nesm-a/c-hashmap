test:
	gcc -Wall -Wextra -fsanitize=address,undefined -o /tmp/hm_test hashmap.c test.c && /tmp/hm_test
