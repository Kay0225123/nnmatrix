# Things I will implement

- A matrix library (all operations):

Multiply (multiply_matrix): the core operation. A layer computes output = weights × input.
Add (add_matrix): adds the bias to each layer's output.
Subtract (subtract_matrix): computes the error (prediction minus target) and the weight updates.
Transpose: needed for backpropagation. 
Element-wise multiply (Hadamard product): multiplies matching positions, used in backprop.
Scalar multiply: scales gradients by the learning rate.
Apply a function to every element: for activation functions.
Random initialization: fill weights with small random values (rand() scaled to something like -0.5 to 0.5).