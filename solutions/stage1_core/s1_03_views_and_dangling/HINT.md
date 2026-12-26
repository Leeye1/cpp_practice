# Hint

区分参数只读借用、返回新所有权和池内稳定存储。对于 span 截断，先验证 `start`，再用 `size - start` 计算剩余长度，避免 `start + len` 溢出。
