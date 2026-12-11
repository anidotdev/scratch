# Softmax Regression (intuition)

Linear regression can't be used since it works on continuous data, but here we have categorical data.

Example: a tiny image with 4 pixels.

```math
x = \begin{bmatrix} x_1 \\ x_2 \\ x_3 \\ x_4 \end{bmatrix}
```

- $p(\text{cat}) = 0.21$
- $p(\text{chick}) = 0.69$
- $p(\text{Dog}) = 0.10$

Ans = chick.

## One-hot encoding

Our target vector is $y \in \{0,1\}^q$.

| class | one-hot representation |
| --- | --- |
| cat | $\begin{bmatrix} 1 & 0 & 0 \end{bmatrix}$ |
| chick | $\begin{bmatrix} 0 & 1 & 0 \end{bmatrix}$ |
| Dog | $\begin{bmatrix} 0 & 0 & 1 \end{bmatrix}$ |

The general representation of a class is $y \in \{0,1\}^q$.

## Producing scores

```math
O_j = w_j^T x + b_j
```

- $O_j$ = score for class $j$
- $x$ = input feature vector
- $w_j$ = weight vector associated with class $j$
- $b_j$ = bias associated with class $j$
- $T$ = transpose

For our example, we have:

```math
\begin{aligned}
O_1 &= w_1^T x + b_1 \\
O_2 &= w_2^T x + b_2 \\
O_3 &= w_3^T x + b_3
\end{aligned}
```

The outputs are called logits.

Suppose our model produces:

```math
O = \begin{bmatrix} 1.0 & 0.2 & 0.3 \end{bmatrix}
```

The problem is that these scores are not probabilities, so we use softmax.

```math
\hat{y}_j = \frac{e^{O_j}}{\sum_{k=1}^{q} e^{O_k}}
```

where:

- $O_j$ = logit of the class we are calculating
- $e^{O_j}$ = exponential of that logit
- $q$ = total number of classes
- $k$ = index used to iterate
- Denominator = sum of the exponentials of all logits

## Why softmax preserves the highest score

The exponential function is strictly increasing:

```math
a > b \implies e^a > e^b
```

Every exponential is divided by the same integer, so the ordering remains unchanged:

```math
\therefore \arg\max_j O_j = \arg\max_j \hat{y}_j
```

## Shift invariance

Suppose our logits are:

```math
\begin{bmatrix} 1 & 2.2 & 2 & 0.3 \end{bmatrix}
```

Adding 10 to every logit gives:

```math
\begin{bmatrix} 11 & 12.2 & 12 & 10.3 \end{bmatrix}
```

The softmax remains the same. Why?

```math
\frac{e^{O_j + c}}{\sum_k e^{O_k + c}}
= \frac{e^{O_j} e^c}{\sum_k e^{O_k} e^c}
= \frac{e^{O_j}}{\sum_k e^{O_k}}
```

(using the exponent property)

So, $\text{softmax}(O + c) = \text{softmax}(O)$.

## Numerical stability

This property helps with numerical stability. In an actual implementation, we commonly subtract the max logit before calculating the exponential:

```math
\text{softmax}(O) = \text{softmax}(O - O_{\max})
```

## Softmax and logistic regression

Sigmoid function:

```math
\sigma(z) = \frac{1}{1 + e^{-z}}
```

It converts real values into a probability between 0 and 1.

Softmax does something similar, but for multiple classes. Except when there are exactly 2 classes, softmax reduces to sigmoid.

Derivation: suppose we have 2 logits, $O_1$ and $O_2$. The probability of class 1 is:

```math
P(y=1) = \frac{e^{O_1}}{e^{O_1} + e^{O_2}}
```

Divide the numerator and denominator by $e^{O_1}$:

```math
\frac{e^{O_1}}{e^{O_1} + e^{O_2}}
= \frac{1}{1 + e^{O_2 - O_1}}
```

Let $z = O_1 - O_2$:

```math
\therefore P(y=1) = \frac{1}{1 + e^{-z}}
```

So, sigmoid = binary classification, softmax = multiclass.

## Cross Entropy (TODO)

```math
\hat{y} = \begin{bmatrix} 0.21 & 0.69 & 0.10 \end{bmatrix}
```
