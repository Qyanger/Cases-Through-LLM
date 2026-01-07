import json
from datetime import datetime
import os

# 菜单文件和用户数据文件
menu_file = "menu.json"
user_data_file = "users.json"

# 加载菜单
def load_menu():
    if os.path.exists(menu_file):
        with open(menu_file, "r", encoding="utf-8") as f:
            return json.load(f)
    else:
        print("菜单文件不存在，请检查菜单配置。")
        return {}

# 加载或初始化用户数据
def load_user_data():
    if os.path.exists(user_data_file):
        with open(user_data_file, "r", encoding="utf-8") as f:
            return json.load(f)
    return {}

def save_user_data(user_data):
    with open(user_data_file, "w", encoding="utf-8") as f:
        json.dump(user_data, f, ensure_ascii=False, indent=4)

# 用户登录
def user_login(user_data):
    username = input("请输入用户名: ")

    if username not in user_data:
        print(f"欢迎 {username}, 新用户！")
        user_data[username] = {"orders": []}
        save_user_data(user_data)
    else:
        print(f"欢迎回来, {username}！")
        
    return username, user_data

# 显示菜单
def display_menu(menu):
    print("\n菜单:")
    for dish, price in menu.items():
        print(f"{dish}: ¥{price}")
    print()

# 查看菜单
def view_menu(menu):
    print("\n当前菜单：")
    for dish, price in menu.items():
        print(f"{dish}: ¥{price}")
    print()

# 查看当前订单
def view_current_order(user_data, username):
    user_orders = user_data[username]["orders"]
    if not user_orders:
        print("当前没有订单。\n")
    else:
        current_order = user_orders[-1]
        print(f"当前订单（最近的订单）：")
        for dish, details in current_order["order_items"].items():
            print(f"{dish}: ¥{details['price']} x {details['quantity']}")
        print(f"下单时间: {current_order['order_time']}\n")

# 查看历史订单
def view_history_order(user_data, username):
    orders = user_data[username]["orders"]
    if not orders:
        print("当前没有历史订单。\n")
    else:
        print(f"{username} 的历史订单:")
        for order in orders:
            print(f"\n订单时间: {order['order_time']}")
            for dish, details in order["order_items"].items():
                print(f"{dish}: ¥{details['price']} x {details['quantity']}")
        print()

# 加菜
def add_dish(user_data, username, menu):
    view_menu(menu)
    dish_name = input("请输入要加的菜名: ")

    if dish_name in menu:
        quantity = int(input(f"请输入要加的数量 ({dish_name}): "))
        price = menu[dish_name]
        
        # 检查该用户是否已经有订单，如果有，尝试查找是否已有该菜品
        user_orders = user_data[username]["orders"]
        if user_orders:
            # 获取最新的一笔订单
            last_order = user_orders[-1]
            if dish_name in last_order["order_items"]:
                last_order["order_items"][dish_name]["quantity"] += quantity
                print(f"已在当前订单中增加 {quantity} 份 {dish_name}。\n")
            else:
                last_order["order_items"][dish_name] = {"price": price, "quantity": quantity}
                print(f"已在当前订单中新增 {quantity} 份 {dish_name}。\n")
        else:
            # 如果用户没有任何订单，创建新的订单
            new_order = {
                "order_items": {
                    dish_name: {"price": price, "quantity": quantity}
                },
                "order_time": datetime.now().strftime("%Y-%m-%d %H:%M:%S")
            }
            user_orders.append(new_order)
            print(f"已创建新订单，加入 {quantity} 份 {dish_name}。\n")
        
        # 更新订单时间
        user_data[username]["orders"] = user_orders
        save_user_data(user_data)

    else:
        print("菜单中没有这个菜，请重新选择。\n")

# 减菜
def remove_dish(user_data, username):
    user_orders = user_data[username]["orders"]
    if not user_orders:
        print("当前没有菜品可以减。\n")
        return
    print("当前订单:")
    last_order = user_orders[-1]
    for dish, details in last_order["order_items"].items():
        print(f"{dish}: ¥{details['price']} x {details['quantity']}")
    
    dish_name = input("请输入要减的菜名: ")
    if dish_name in last_order["order_items"]:
        quantity = int(input(f"请输入要减的数量 ({dish_name}): "))
        if quantity >= last_order["order_items"][dish_name]["quantity"]:
            del last_order["order_items"][dish_name]
            print(f"{dish_name} 已从订单中删除。\n")
        else:
            last_order["order_items"][dish_name]["quantity"] -= quantity
            print(f"已减 {quantity} 份 {dish_name}。\n")
        
        # 更新订单时间
        last_order["order_time"] = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        save_user_data(user_data)
    else:
        print("没有找到此菜品，请重新选择。\n")

# 提交订单
def submit_order(user_data, username):
    user_orders = user_data[username]["orders"]
    if not user_orders:
        print("当前没有订单可以提交。\n")
    else:
        # 提交当前订单
        current_order = user_orders[-1]
        
        # 设置提交订单的时间
        current_order["order_time"] = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        
        print(f"订单提交成功！\n提交订单内容：")
        for dish, details in current_order["order_items"].items():
            print(f"{dish}: ¥{details['price']} x {details['quantity']}")
        print(f"下单时间: {current_order['order_time']}\n")
        
        # 提交后清空当前订单并创建新订单
        user_orders.append({"order_items": {}, "order_time": ""})
        save_user_data(user_data)
        print("已创建一个空订单，您可以继续点菜。\n")


# 主程序逻辑
def main():
    print("欢迎使用扫码点菜系统！")
    menu = load_menu()
    if not menu:
        print("菜单加载失败，程序无法继续。")
        return

    user_data = load_user_data()
    username, user_data = user_login(user_data)

    while True:
        print("1. 查看当前订单")
        print("2. 查看历史订单")
        print("3. 查看菜单")
        print("4. 加菜")
        print("5. 减菜")
        print("6. 提交订单")
        print("7. 退出系统")
        choice = input("请选择操作: ")

        if choice == '1':
            view_current_order(user_data, username)
        elif choice == '2':
            view_history_order(user_data, username)
        elif choice == '3':
            view_menu(menu)
        elif choice == '4':
            add_dish(user_data, username, menu)
        elif choice == '5':
            remove_dish(user_data, username)
        elif choice == '6':
            submit_order(user_data, username)
        elif choice == '7':
            print("感谢使用扫码点菜系统！再见！")
            break
        else:
            print("无效选项，请重新选择。\n")

if __name__ == "__main__":
    main()
