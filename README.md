# Simple Memory Allocator
**This project is for educational purposes only!**

This project implements a memory allocator using a pool allocator. The concept, code, and design are from [8dcc](https://github.com/8dcc). You can check the article that I used in this [project](https://8dcc.github.io/programming/pool-allocator.html) or visit the 8dcc's [project repository](https://github.com/8dcc/libpool).

## Functions
1. Use **pool_new** to create a new pool with free chunks
2. Use **pool_alloc** to get a free chunk
3. Use **pool_expand** to create new array of free chunks with different size
4. Use **free_pool** to free a chunk
5. Use **pool_destroy** to free the pool