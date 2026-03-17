extends SandboxKernel # 没错，直接继承你写的 C++ 类！

func _ready():
	# 调用你在 C++ 里写的那个函数
	test_bridge()
