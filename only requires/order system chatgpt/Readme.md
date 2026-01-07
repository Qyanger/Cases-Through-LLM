## 复现的代码中函数
1. load_menu()
功能: 加载菜单文件 menu.json。
返回: 如果文件存在，返回菜单数据（字典形式），否则返回空字典。
2. load_user_data()
功能: 加载用户数据文件 users.json。
返回: 返回用户数据字典，如果文件不存在，返回空字典。
3. save_user_data(user_data)
功能: 将更新后的用户数据保存到 users.json 文件。
参数: user_data — 用户数据字典。
4. user_login(user_data)
功能: 用户登录（或注册新用户）。
参数: user_data — 用户数据字典。
返回: 返回用户名和更新后的用户数据。
5. display_menu(menu)
功能: 显示菜单（打印菜单和价格）。
参数: menu — 菜单数据字典。
6. view_menu(menu)
功能: 查看当前菜单，并打印每个菜品的名称和价格。
参数: menu — 菜单数据字典。
7. view_current_order(user_data, username)
功能: 查看当前订单。
参数: user_data — 用户数据字典, username — 当前用户名。
返回: 打印当前用户最近的订单内容。
8. view_history_order(user_data, username)
功能: 查看历史订单。
参数: user_data — 用户数据字典, username — 当前用户名。
返回: 打印当前用户的历史订单。
9. add_dish(user_data, username, menu)
功能: 向当前订单添加菜品。
参数: user_data — 用户数据字典, username — 当前用户名, menu — 菜单数据字典。
返回: 更新用户的订单并保存。
10. remove_dish(user_data, username)
功能: 从当前订单中移除菜品。
参数: user_data — 用户数据字典, username — 当前用户名。
返回: 更新用户的订单并保存。
11. submit_order(user_data, username)
功能: 提交当前订单，并清空当前订单，创建一个新空订单。
参数: user_data — 用户数据字典, username — 当前用户名。
返回: 更新用户数据并保存。
12. main()
功能: 主程序逻辑，用户通过命令行选择不同操作（查看订单、加菜、减菜、提交订单等）。
返回: 根据用户选择调用相应的函数进行操作，直到用户选择退出。

## 对话内容
对话内容仅仅给出了需求，没有要求封装以及输出界面的优化默认没有进行封装，gpt基本完成了这个小程序的功能，同时还有一个意外的功能（查看订单时候加载的是上一次的订单 意味着程序可以退出再进入）
对话链接：https://chatgpt.com/share/67b6ddcb-3d58-800e-9d96-a175e93ba2e7
