from PIL import Image, ImageDraw

# Create 32x32 icon for EDA Tool
size = 32
img = Image.new('RGBA', (size, size), (0, 0, 0, 0))
draw = ImageDraw.Draw(img)

# Draw circuit board style background
draw.rectangle([0, 0, size-1, size-1], fill=(40, 45, 55, 255), outline=(100, 200, 255, 255), width=2)

# Draw logic gate symbol (simplified AND gate)
gate_color = (100, 200, 255, 255)

# Gate body
draw.arc([6, 8, 22, 24], 270, 90, fill=gate_color, width=2)
draw.line([6, 8, 6, 24], fill=gate_color, width=2)
draw.line([6, 8, 14, 8], fill=gate_color, width=2)
draw.line([6, 24, 14, 24], fill=gate_color, width=2)

# Input pins
draw.line([2, 12, 6, 12], fill=gate_color, width=2)
draw.line([2, 20, 6, 20], fill=gate_color, width=2)

# Output pin
draw.line([22, 16, 26, 16], fill=gate_color, width=2)

# Small dots at connections
draw.ellipse([1, 11, 3, 13], fill=gate_color)
draw.ellipse([1, 19, 3, 21], fill=gate_color)
draw.ellipse([25, 15, 27, 17], fill=gate_color)

# Save as PNG
img.save('assets/icon.png', 'PNG')
print("Icon created: assets/icon.png (32x32)")

# Also create a larger version for the window icon
size = 64
img_large = Image.new('RGBA', (size, size), (0, 0, 0, 0))
draw_large = ImageDraw.Draw(img_large)

# Scale up the design
draw_large.rectangle([0, 0, size-1, size-1], fill=(40, 45, 55, 255), outline=(100, 200, 255, 255), width=3)

# Gate body (scaled 2x)
draw_large.arc([12, 16, 44, 48], 270, 90, fill=gate_color, width=3)
draw_large.line([12, 16, 12, 48], fill=gate_color, width=3)
draw_large.line([12, 16, 28, 16], fill=gate_color, width=3)
draw_large.line([12, 48, 28, 48], fill=gate_color, width=3)

# Input pins
draw_large.line([4, 24, 12, 24], fill=gate_color, width=3)
draw_large.line([4, 40, 12, 40], fill=gate_color, width=3)

# Output pin
draw_large.line([44, 32, 52, 32], fill=gate_color, width=3)

# Small dots
draw_large.ellipse([2, 22, 6, 26], fill=gate_color)
draw_large.ellipse([2, 38, 6, 42], fill=gate_color)
draw_large.ellipse([50, 30, 54, 34], fill=gate_color)

img_large.save('assets/icon_64.png', 'PNG')
print("Icon created: assets/icon_64.png (64x64)")
