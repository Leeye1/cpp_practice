# Hint

先逐项检查构造函数是否允许隐式转换、查询接口是否为 const，再检查“const 对象内部的 unique_ptr”是否真的让指向元素不可写。缓存查询要考虑先 miss 后 insert 的顺序。
