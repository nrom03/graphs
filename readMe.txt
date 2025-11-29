The graph input csv file structure takes two or more nodes to show a connection between the two of them.
This structure applies to both directed and indirected graphs, it is on me to make sure that I do not mix the two types up within one file

You declare the names of nodes in here, programs in here will be smart enough to take this file and turn it into either an adjacency matrix or an adjacency list depending on the number of vertices and edges
present.

There is an additional option below nodes to force it to be conerted to either type of format.

Example:

USING_NODES:a,b,c,d,e,f // These declare the nodes to be present in the graph
FORCE_STRUCTURE:MATRIX // Forces the program to turn the nodes into an adjacency matrix
a,b // a and b are connected, but only a goes to b. If this were an indirected graph impl. this would imply that b,a,1 is also true. For directed impl, b,a will default to 1
