import json
import os
from datetime import datetime

# 文件配置
MENU_FILE = "./点菜系统deepseek/menu.json"
USERS_FILE = "./点菜系统deepseek/users.json"

def initialize_files():
    """初始化数据文件"""
    # 创建默认菜单
    if not os.path.exists(MENU_FILE):
        default_menu = {
            "鱼香肉丝": 25,
            "宫保鸡丁": 30,
            "麻婆豆腐": 20,
            "回锅肉": 35,
            "水煮鱼": 40,
            "酸辣土豆丝": 15
        }
        with open(MENU_FILE, "w", encoding="utf-8") as f:
            json.dump(default_menu, f, ensure_ascii=False, indent=2)
    
    # 创建空用户文件
    if not os.path.exists(USERS_FILE):
        with open(USERS_FILE, "w", encoding="utf-8") as f:
            json.dump({}, f)

def load_menu():
    """加载菜单数据"""
    with open(MENU_FILE, "r", encoding="utf-8") as f:
        return json.load(f)

def load_users():
    """加载用户数据"""
    with open(USERS_FILE, "r", encoding="utf-8") as f:
        return json.load(f)

def save_users(users):
    """保存用户数据"""
    with open(USERS_FILE, "w", encoding="utf-8") as f:
        json.dump(users, f, ensure_ascii=False, indent=2)

def user_login(users):
    """用户登录/注册"""
    while True:
        username = input("请输入用户名：").strip()
        if not username:
            print("用户名不能为空！")
            continue
            
        # 新用户注册
        if username not in users:
            users[username] = {"orders": []}
            save_users(users)
            print(f"新用户 {username} 注册成功！")
        return username

def create_order():
    """创建新订单模板"""
    return {
        "order_items": {},
        "order_time": datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    }

def show_menu(menu):
    """显示菜单"""
    print("\n=== 今日菜单 ===")
    for idx, (dish, price) in enumerate(menu.items(), 1):
        print(f"{idx:2d}. {dish:8} - {price:3d}元")

def show_current_order(order):
    """显示当前订单"""
    print("\n=== 当前订单 ===")
    if not order["order_items"]:
        print("（空订单）")
        return
    
    total = 0
    for dish, info in order["order_items"].items():
        subtotal = info["price"] * info["quantity"]
        total += subtotal
        print(f"· {dish:6} ×{info['quantity']:2d} = {subtotal:4d}元")
    print(f"下单时间：{order['order_time']}")
    print(f"订单总计：{total}元")

def show_order_history(orders):
    """显示历史订单"""
    print("\n=== 历史订单 ===")
    if not orders:
        print("暂无历史订单记录")
        return
    
    for idx, order in enumerate(orders, 1):
        print(f"\n订单 {idx} [{order['order_time']}]")
        total = 0
        for dish, info in order["order_items"].items():
            subtotal = info["price"] * info["quantity"]
            total += subtotal
            print(f"  {dish:6} ×{info['quantity']:2d} @{info['price']}元 = {subtotal}元")
        print(f"订单总计：{total}元")

def add_dish(current_order, menu):
    """添加菜品"""
    show_menu(menu)
    try:
        dish_num = int(input("请输入菜品编号：")) - 1
        dish = list(menu.keys())[dish_num]
        price = menu[dish]
        quantity = int(input("请输入数量："))
        
        if quantity <= 0:
            print("数量必须大于0！")
            return
        
        if dish in current_order["order_items"]:
            current_order["order_items"][dish]["quantity"] += quantity
        else:
            current_order["order_items"][dish] = {
                "price": price,
                "quantity": quantity
            }
        current_order["order_time"] = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        print(f"已添加 {dish} ×{quantity}")
    
    except (IndexError, ValueError):
        print("输入无效！")

def remove_dish(current_order):
    """减少菜品"""
    if not current_order["order_items"]:
        print("当前订单为空！")
        return
    
    try:
        items = list(current_order["order_items"].keys())
        print("\n当前菜品：")
        for i, dish in enumerate(items, 1):
            print(f"{i}. {dish}")
        
        dish_num = int(input("请输入菜品编号：")) - 1
        dish = items[dish_num]
        current_qty = current_order["order_items"][dish]["quantity"]
        
        qty = int(input(f"当前数量 {current_qty}，要减少多少："))
        if qty <= 0:
            print("数量必须大于0！")
            return
        
        if qty >= current_qty:
            del current_order["order_items"][dish]
        else:
            current_order["order_items"][dish]["quantity"] -= qty
        
        current_order["order_time"] = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        print(f"已减少 {dish} ×{qty}")
    
    except (IndexError, ValueError):
        print("输入无效！")

def order_operations(username):
    """订单管理主界面"""
    menu = load_menu()
    users = load_users()
    user_data = users[username]
    
    # 创建新订单
    current_order = create_order()
    user_data["orders"].append(current_order)
    save_users(users)
    
    while True:
        print("\n请选择操作：")
        print("1. 加菜")
        print("2. 减菜")
        print("3. 查看当前订单")
        print("4. 查看历史订单")
        print("5. 查看菜单")
        print("6. 提交订单并退出")
        choice = input(">>> ")
        
        if choice == "1":
            add_dish(current_order, menu)
            save_users(users)
        
        elif choice == "2":
            remove_dish(current_order)
            save_users(users)
        
        elif choice == "3":
            show_current_order(current_order)
        
        elif choice == "4":
            # 显示除当前订单外的历史记录
            show_order_history(user_data["orders"][:-1])
        
        elif choice == "5":
            show_menu(menu)
        
        elif choice == "6":
            print("\n订单已提交！")
            return
        
        else:
            print("无效输入！")

def main():
    initialize_files()
    users = load_users()
    
    print("\n=== 扫码点餐系统 ===")
    username = user_login(users)
    print(f"\n欢迎您，{username}！")
    order_operations(username)
    print("感谢使用，再见！")

if __name__ == "__main__":
    main()