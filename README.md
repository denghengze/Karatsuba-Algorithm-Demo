# Karatsuba-Algorithm-Demo
This repository implements and benchmarks the Karatsuba multiplication algorithm for arbitrary-precision big integers, alongside the naive grade-school big integer multiplication.The experiment focuses on measuring runtime scaling behavior, denoising raw timing data, visualizing results with Matplotlib, and fitting the asymptotic complexity curve.

Key contents:

1.C implementation of naive big integer multiplication and recursive Karatsuba multiplication;

2.Runtime measurement for different digit lengths (ranging from 100 to 100,000 digits);

3.Data preprocessing: noise reduction, outlier filtering;

4.Visualization: scatter plots & runtime trend lines;

5.Curve fitting: quadratic polynomial regression and log-log linear regression to estimate the complexity exponent. The fitted exponent approximates consistent with the theoretical complexity of Karatsuba algorithm;

6.Analysis of runtime anomalies at specific thresholds, which are caused by the cutoff threshold in recursive Karatsuba implementation and memory allocation overhead .

Karatsuba outperforms naive multiplication significantly when the number of digits is large . For small-scale inputs, recursion overhead and memory allocation cost dominate, leading to noisy and unstable timing results.

本仓库实现并基准测试了任意精度大整数的Karatsuba乘法算法，同时实现了传统竖式大数乘法作为对照。本实验重点测量算法运行时间随规模的变化规律，对原始计时数据降噪，使用Matplotlib可视化实验结果，并拟合渐近复杂度曲线。

主要内容：

1、采用C语言实现朴素大数乘法与递归Karatsuba乘法；

2、针对不同位数（100至100000位）开展运行耗时测量；

3、数据预处理：降噪、异常值过滤；

4、可视化：散点图与耗时趋势折线图；

5、曲线拟合：二次多项式回归、双对数线性回归，估算复杂度指数。拟合得到的指数与Karatsuba算法理论复杂度基本吻合；

6、分析特定阈值位置出现的耗时异常现象，该现象源于递归Karatsuba 现中的切换阈值以及内存分配开销。

当大数位数较大时，Karatsuba算法相比朴素乘法拥有显著性能优势；对于小规模输入，递归开销与内存分配成本占据主导，计时结果噪声大且稳定性差。
