# 【最关键的一行】：必须继承你写的 C++ 类名，而不是 Node2D
extends SandboxKernel

func _ready():
	# 现在你可以直接调用了，因为“你”就是 SandboxKernel
	test_bridge() 
	
	# 你甚至可以打印一下我们刚才在 C++ 里写的 speed 属性
	print("当前内核游动速度: ", speed)
