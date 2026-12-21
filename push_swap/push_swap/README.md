*This project has been created as part of the 42 curriculum by jelau, njun-hao*

#		PUSH_SWAP

##	Description
The Push swap project is a very simple and highly straightforward algorithm project:
data must be sorted.
You have at your disposal a set of integer values, 2 stacks, and a set of operations to
manipulate both stacks.

####	List of operations
sa (swap a):\
&emsp;Swap the first two elements at the top of stack a. Do nothing if there is only one or no elements.\
sb (swap b):\
&emsp;Swap the first two elements at the top of stack b. Do nothing if there is only one or no elements.\
ss :\
&emsp;sa and sb at the same time.\
pa (push a):\
&emsp;Take the first element at the top of b and put it at the top of a. Do nothing if b is empty.\
pb (push b):\
&emsp;Take the first element at the top of a and put it at the top of b. Do nothing if a is empty.\
ra (rotate a):\
&emsp;Shift up all elements of stack a by one. The first element becomes the last one.\
rb (rotate b):\
&emsp;Shift up all elements of stack b by one. The first element becomes the last one.\
rr :\
&emsp;ra and rb at the same time.\
rra (reverse rotate a):\
&emsp;Shift down all elements of stack a by one. The last element becomes the first one.\
rrb (reverse rotate b):\
&emsp;Shift down all elements of stack b by one. The last element becomes the first one.\
rrr :\
&emsp;rra and rrb at the same time.
##	Instructions
Creating the program, cd into push_swap's directory
```
make
```

###	Arguments format
####	options
```--bench```, displays benchmark at the end
#### algorithm's complexity (select one, omitting it defaults to --adaptive)
```--simple```, uses the simple algorithm\
```--medium```, uses the medium algorithm\
```--complex```, uses the complex algorithm\
```--adaptive```, uses the adaptive algorithm, which uses
-	simple if disorder < 0.2
-	medium if disorder >= 0.2 && disorder < 0.5
-	complex if disorder >= 0.5


####	Example
```
./push_swap --bench --simple [numbers]
```

##	Algorithm

###	Simple Algorithm: Min Max Sort: `minmax_sort()`

Min max sort is the simplest strategy that avoids a naive approach. After indexing the values, it splits them into only two buckets (the smaller half and the bigger half) and pushes them to b, so every comparison is a plain integer compare and the logic stays minimal. The weakness is on the way back: b is only ordered by bucket, so finding the next biggest element can mean searching through up to half the stack, which costs O(n²) rotations overall. It is easy to implement and verify, which makes it a good baseline.

1. index stack a from smallest to biggest starting from 0
2. use ra to rotate stack a and pb to push the n-th chunk elements (biggest numbers first) to stack b
3. repeat step 2 for consecutive chunk till stack a is empty
4. use rb to rotate stack b and pa to push the 0th chunk elements to stack a (push biggest elements first)
5. repeat step 4 for consecutive chunk till stack b is empty


###	Medium Algorithm: Chunk Sort 'chunk_sort()`

Chunk sort improves on min max sort by splitting the indexed values into about floor(sqrt(n)) chunks instead of 2. Pushing to b costs more with more chunks, since each chunk needs its own pass over a, but pulling back to a costs less, since b is ordered chunk by chunk and the next biggest element is always within the top chunk. sqrt(n) balances the two costs, giving roughly O(n * sqrt(n)) rotations instead of the O(n²) of min max sort, without needing any bit manipulation. The last chunk takes the remainder because floor(sqrt(n)) rarely divides n evenly.

1. prepare floor(sqrt(stack->size)) chunks (last chunk may have more elements than other chunks)
2. index stack a from smallest to biggest starting from 0
3. use ra to rotate stack a and pb to push the n-th chunk elements (biggest numbers first) to stack b
4. repeat step 3 for consecutive chunk till stack a is empty
5. use rb to rotate stack b and pa to push the 0th chunk elements to stack a (push biggest elements first)
6. repeat step 5 for consecutive chunk till stack b is empty

###	Complex Algorithm: Radix Sort `radix_sort()`

Radix sort doesn't compare elements at all. It sorts one bit at a time, from the least significant bit to the most significant, and each pass is stable, so the order established by earlier bits is never undone. Each pass costs at most about 2n operations (one ra or pb per element, then one pa per pushed element), and the maximum number of passes depends only on the bit width which is 32 for `unsigned int`, not on how scrambled the input is. That gives us (32n) But for the the case where we do not know the number of bits of the type, this can be generalized to O(n log n) .

$$
\begin{aligned}
2^k &\geq n \quad \text{where } n \text{ is the maximum number of distinct elements and } k \text{ is the number of bits for the type} \\[6pt]
\log_2(2^k) &\geq \log_2(n) \\[6pt]
k\log_2(2) &\geq \log_2(n) \\[6pt]
k &\geq \log_2(n)
\end{aligned}
$$

1. we first shift our signed integer to an unsigned integer that ranges from 0 to `UINT_MAX` (4294967295) which is removes the 0th bit from representing the sign allowing us to sort using bitwise operation.
2. apply a mask for the last digit of the binary representation to only check the n column of the binary representation of all the integers.
3. use `ra`, `rra`, and `pb` to push any of them with a 0 to stack b
4. use `pa` to push all integers back to stack a till it is empty.
5. repreat step 2 to step 5 for the column n - 1 column of the binary till we reach the 0th bit in the binary representation or till it is sorted.

### Mini sort
A Efficient sort used by `minmax_sort()`, `chunk_sort()`, and `radix_sort()` for input of 2 to 5 integers as the three sorts is not as efficient as possible for small number of integers.

- If there is 2 integers and unsorted, just run `sa`.
- If there is 3 integers and unsorted, we will run `sort_three()` which will use a mixture of `ra`, `rra`, and `sa` which will be at most two operations.
- If there is 4 integers and unsorted, we will push the smallest integer to stack b with `ra`, `rra`, `pb`, run `sort_three()`, then push the smallest integer back to stack a with 'pa'.
- If there is 5 integers and unsorted, we will push the two smallest integer to stack b with `ra`, `rra`, `pb` (smallest first, then second smallest), run `sort_three()`, then push the two minimum integer back to stack a with `pa`.



##	Contribution
There are some overlaps but generally the contribution is split as followed

####	jelau
-	input handling
	-	flag handling
	-	number handling
-	chunk sort
-	minmax sort
-	mini sort
-	Makefile

####	njun-hao
-	displaying the bench
-	calculating disorder
-	operations
-	radix sort
-	adaptive sort

##	Resources
1. [selection sort](https://www.youtube.com/shorts/nadI4BM0Bvw)
2. [bubble sort](https://www.youtube.com/shorts/VxD5ENIH1rY)
3. [merge sort](https://www.youtube.com/shorts/FiZ_BfSI6XI)
4. [l4n1skyy](https://github.com/l4n1skyy/42_push_swap) on time-complexity of a algorithm.
5. ChatGPT for the help of converting text to latexV