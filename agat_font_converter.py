# Claude 4 Sonnet

from PIL import Image
import sys

def convert_font_image_to_c(image_path, output_path):
    # Open the image
    try:
        img = Image.open(image_path)
        img = img.convert('L')  # Convert to grayscale
        print(f"Image size: {img.width}x{img.height}")
        
        if img.width != 241 or img.height != 103:
            print(f"Warning: Expected 241x103, got {img.width}x{img.height}")
            
    except Exception as e:
        print(f"Error opening image: {e}")
        return
    
    # Extract font data
    font_data = []
    
    # Process 6 rows of 16 characters each
    for char_row in range(6):
        for char_col in range(16):
            char_pixels = []
            
            # Calculate character position in image
            # Account for 1-pixel borders
            start_x = 1 + char_col * 15  # 14 pixels per char + 1 separator
            start_y = 1 + char_row * 17  # 16 pixels per char + 1 separator
            
            # Extract 7x8 character (each pixel is 2x2 in image)
            for pixel_row in range(8):
                row_bits = []
                for pixel_col in range(7):
                    # Sample the 2x2 area for this pixel
                    img_x = start_x + pixel_col * 2
                    img_y = start_y + pixel_row * 2
                    
                    # Check if pixel is white (>128) or black (<=128)
                    pixel_value = img.getpixel((img_x, img_y))
                    is_white = pixel_value > 128
                    row_bits.append('1' if is_white else '0')
                
                char_pixels.append(row_bits)
            
            font_data.append(char_pixels)
    
    # Generate C code with binary literals
    with open(output_path, 'w') as f:
        f.write("// Agat-7 font data - 7x8 characters, ASCII 32-127\n")
        f.write("// Generated from bitmap image\n")
        f.write("// Each row uses binary literal arithmetic for visual representation\n\n")
        f.write("uint8_t agat7_font[96][8] = {\n")
        
        for i, char_data in enumerate(font_data):
            ascii_code = i + 32
            char_name = chr(ascii_code) if 32 <= ascii_code <= 126 else '?'
            
            f.write(f"    // Character {ascii_code} ('{char_name}')\n")
            f.write("    {\n")
            
            for row_idx, row in enumerate(char_data):
                # Create binary literal with visual spacing
                binary_str = ''.join(row)
                
                # Pad to 8 bits (add trailing zero)
                binary_padded = binary_str + '0'
                
                # Format as binary literal
                f.write(f"        0b{binary_padded},\n")
            
            if i < len(font_data) - 1:
                f.write("    },\n\n")
            else:
                f.write("    }\n")
        
        f.write("};\n")
    
    print(f"Font data written to {output_path}")
    print(f"Processed {len(font_data)} characters")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python font_converter.py <input_image.png> <output_font.c>")
        sys.exit(1)
    
    input_file = sys.argv[1]
    output_file = sys.argv[2]
    
    convert_font_image_to_c(input_file, output_file)
