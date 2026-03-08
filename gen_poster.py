from PIL import Image, ImageDraw, ImageFont
import math

# 创建 800x600 的图片
img = Image.new('RGB', (800, 600), color='#1a1a2e')
draw = ImageDraw.Draw(img)

# 绘制印刷风格的 CMYK 四色条纹背景
colors = [
    (0, 255, 255),    # 青色 (Cyan)
    (255, 0, 255),    # 品红 (Magenta)
    (255, 255, 0),    # 黄色 (Yellow)
    (0, 0, 0),        # 黑色 (Key/Black)
]

# 绘制斜向条纹
stripe_width = 40
for i in range(-800, 1600, stripe_width):
    color = colors[(i // stripe_width) % 4]
    pts = [(i, 0), (i + 400, 0), (i - 200, 600), (i + 200, 600)]
    draw.polygon(pts, fill=color)

# 添加一些装饰性的圆点（模拟印刷网点）
for x in range(0, 800, 60):
    for y in range(0, 600, 60):
        radius = 15 + 10 * math.sin(x * 0.1) * math.cos(y * 0.1)
        draw.ellipse([x - radius, y - radius, x + radius, y + radius], 
                     fill=(255, 255, 255, 100))

# 添加一个半透明的遮罩层让文字更清晰
overlay = Image.new('RGBA', (800, 600), (0, 0, 0, 150))
img.paste(overlay, (0, 0), overlay)

# 加载中文字体
font_path = "/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc"
font = ImageFont.truetype(font_path, 100)

# 绘制文字
text = "老王印刷"
bbox = draw.textbbox((0, 0), text, font=font)
text_width = bbox[2] - bbox[0]
text_height = bbox[3] - bbox[1]
x = (800 - text_width) // 2
y = (600 - text_height) // 2 - 30
draw.text((x, y), text, fill="white", font=font)

# 添加装饰性边框
draw.rectangle([10, 10, 790, 590], outline="white", width=3)

# 保存图片
img.save("/tmp/laowang_poster_python.png")
print("生成成功：/tmp/laowang_poster_python.png")
