import numpy as np
import matplotlib.pyplot as plt
import pandas as pd

plt.rcParams['font.sans-serif'] = ['SimHei']
plt.rcParams['axes.unicode_minus'] = False

data = pd.read_csv("data.csv")

x = data["Digits"]
y1 = data["Multiple_Time_ms"]
y2 = data["Karatsuba_Time_ms"]
length = len(x)
plt.scatter(x, y1, c='r', marker='x', label="Multiple")
plt.scatter(x, y2, c='g', marker='x', label="Karatsuba")
plt.title('Algorithms Comparation')
plt.ylabel('time/ms')
plt.xlabel('digits')

"""
#二次函数回归模型
A0 = length
A1 = 0
A2 = 0
A3 = 0
A4 = 0
B1 = 0
B2 = 0
B3 = 0
for i in range(length) :
    tempx = x[i]
    tempy = y1[i]
    A1 += tempx
    A2 += tempx**2
    A3 += tempx**3
    A4 += tempx**4
    B1 += ( tempx**2 ) * tempy
    B2 += tempx * tempy
    B3 += tempy

D0 = A4*A2*A0 - A1*A1*A4 - A3*A3*A0 + A3*A1*A2 + A2*A3*A1 - A2*A2*A2
D1 = B1*A2*A0 - B1*A1*A1 - A3*B2*A0 + A1*A3*B3 + A2*B2*A1 - A2*A2*B3
D2 = A4*B2*A0 - A1*B3*A4 - B1*A3*A0 + A1*A2*B1 + A2*A3*B3 - A2*B2*A2
D3 = A4*A2*B3 - A4*A1*B2 - A3*A3*B3 + A3*A2*B2 + B1*A3*A1 - B1*A2*A2

a = D1/D0
b = D2/D0
c = D3/D0

"""

x_mean = np.mean(x)
x_cent = x - x_mean

A0 = length
A1 = np.sum(x_cent)
A2 = np.sum(x_cent ** 2)
A3 = np.sum(x_cent ** 3)
A4 = np.sum(x_cent ** 4)
B1 = np.sum( (x_cent**2) * y1 )
B2 = np.sum( x_cent * y1 )
B3 = np.sum(y1)


D0 = A4*A2*A0 - A1*A1*A4 - A3*A3*A0 + A3*A1*A2 + A2*A3*A1 - A2*A2*A2
D1 = B1*A2*A0 - B1*A1*A1 - A3*B2*A0 + A1*A3*B3 + A2*B2*A1 - A2*A2*B3
D2 = A4*B2*A0 - A1*B3*A4 - B1*A3*A0 + A1*A2*B1 + A2*A3*B3 - A2*B2*A2
D3 = A4*A2*B3 - A4*A1*B2 - A3*A3*B3 + A3*A2*B2 + B1*A3*A1 - B1*A2*A2

a = D1 / D0
b = D2 / D0
c = D3 / D0
print(f"a = {a:.6f}, b = {b:.6f}, c = {c:.6f}")


x_smooth = np.linspace(x.min(), x.max(), 1000)
x_smooth_cent = x_smooth - x_mean
t_smooth = a * x_smooth_cent**2 + b * x_smooth_cent + c
plt.plot(x_smooth, t_smooth, c='orange', lw=1, label=f"Multiple: y = {a:.2e}x^2 + {b:.2f}x + {c:.2f}")

np.random.seed(0)
indices = np.random.permutation(length)
split = int(0.8*length)
train_idx, test_idx = indices[:split], indices[split:]

x_train = x[train_idx]
y2_train = y2[train_idx]
x_test = x[test_idx]
y2_test = y2[test_idx]
#尝试扩增
x_max = np.max(x_train)
x_train_scaled = x_train / 1000.0
x_smooth_scaled = np.linspace(x_train.min()/1000.0, x_train.max()/1000.0, 1000)

def compute_cost(x, y, m, k, n):#均方误差代价函数
    s = len(x)
    prediction = m*(x**k) + n
    return (1.0/(2*s)) * np.sum(np.square(prediction - y))

def gradient_descent(x, y, m, k, n, alpha, iters):#梯度下降
    cost = np.zeros(iters)
    for i in range(iters):
        error = (m*(x**k) + n) - y
        m = m - (alpha/len(x))*np.sum(error*(x**k))
        k = k - (alpha/len(x))*np.sum(error*(m*(x**k)*np.log(x)))
        n = n - (alpha/len(x))*np.sum(error)
        cost[i] = compute_cost(x, y, m, k, n)
    return m, k, n, cost

alpha = 0.00005
iters = 50000
m_init = 2
k_init = 1.583
n_init = 0.01


m , k, n, cost = gradient_descent(x_train_scaled, y2_train, m_init, k_init, n_init, alpha, iters)
print(f"m = {m:.10f}, k = {k:.10f}, n = {n:.10f}")
print(f" J = {cost[-1]:.4f}")


x_fit = np.linspace(x_train.min(), x_train.max(), 1000)
plt.plot(x_fit, m*((x_fit/1000)**k) + n , c='cyan', lw=2, label=f'Karatsuba: y = {m:.8f}x**{k:.3f} + {n:.2f}')
plt.legend()
plt.grid(alpha=0.3)
plt.show()


plt.plot(range(iters), cost, 'b-', lw=1.5)
plt.title('代价函数收敛曲线')
plt.xlabel('迭代次数')
plt.ylabel('代价函数')
plt.grid(alpha=0.3)
plt.show()

y_test_pred = m * ((x_test/1000) ** k) + n

mse = np.mean((y_test_pred - y2_test) ** 2)
mae = np.mean(np.abs(y_test_pred - y2_test))

print(f"MSE = {mse:.4f}")
print(f"MAE = {mae:.4f}")

plt.scatter(y2_test, y_test_pred, c='red', s=60, alpha=0.7, label='测试集样本')
lims = [min(y2_test.min(), y_test_pred.min()), max(y2_test.max(), y_test_pred.max())]
plt.plot(lims, lims, 'k--', lw=1.5, label='理想情况: 预测=真实')
plt.title('测试集评估')
plt.xlabel('真实值')
plt.ylabel('预测值')
plt.xlim(lims)
plt.ylim(lims)
plt.legend()
plt.show()

