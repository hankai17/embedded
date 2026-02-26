#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <linux/fb.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <wchar.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_GLYPH_H

int fd_fb;
struct fb_var_screeninfo var;    /* Current var */
struct fb_fix_screeninfo fix;    /* Current fix */
int screen_size;
unsigned char *fbmem;
unsigned int line_width;
unsigned int pixel_width;

void lcd_put_pixel(int x, int y, unsigned int color) {      // color: 0x00RRGGBB
    unsigned short *pen_16;    
    unsigned int *pen_32;    
    unsigned int red, green, blue;    
    unsigned char *pen_8 = fbmem +
            y * line_width + x * pixel_width;
    pen_16 = (unsigned short *)pen_8;
    pen_32 = (unsigned int *)pen_8;
    switch (var.bits_per_pixel) {
        case 8: {
            *pen_8 = color;
            break;
        }
        case 16: {
            red   = (color >> 16) & 0xff;                   // 565
            green = (color >> 8) & 0xff;
            blue  = (color >> 0) & 0xff;
            color = ((red >> 3) << 11) | ((green >> 2) << 5) | (blue >> 3);
            *pen_16 = color;
            break;
        }
        case 32: {
            *pen_32 = color;
            break;
        }
        default: {
            printf("can't surport %dbpp\n", var.bits_per_pixel);
            break;
        }
    }
}

void draw_bitmap( FT_Bitmap* bitmap,
        FT_Int x, FT_Int y) {
    FT_Int  i, j, p, q;
    FT_Int  x_max = x + bitmap->width;
    FT_Int  y_max = y + bitmap->rows;
    //printf("x = %d, y = %d\n", x, y);
    for ( i = x, p = 0; i < x_max; i++, p++ ) {
        for ( j = y, q = 0; j < y_max; j++, q++ ) {
            if ( i < 0 || j < 0 || i >= var.xres || j >= var.yres)
                continue;
            lcd_put_pixel(i, j, bitmap->buffer[q * bitmap->width + p]);
            //lcd_put_pixel(i, j, 0xFFFFFF);
        }
    }
}

int main(int argc, char **argv)
{
    int i;
    int error;
    FT_Library    library;
    FT_Face       face;
    FT_Vector     pen;
    FT_GlyphSlot  slot;
    //wchar_t *wstr1 = L"哈喽世界gif hello world";
    wchar_t *wstr2 = L"哈喽gifaqidj,呀.。!！";
	//wchar_t *wstr1 = L"https://github.com/hankai17";
	wchar_t *wstr1 = L"aaaaaaaaaaaaaaaaaaaaaaa";

    if (argc != 2) {
        printf("Usage : %s <font_file>\n", argv[0]);
        return -1;
    }
    fd_fb = open("/dev/fb0", O_RDWR);
    if (fd_fb < 0) {
        printf("can't open /dev/fb0\n");
        return -1;
    }
    if (ioctl(fd_fb, FBIOGET_VSCREENINFO, &var)) {
        printf("can't get var\n");
        return -1;
    }
    if (ioctl(fd_fb, FBIOGET_FSCREENINFO, &fix)) {
        printf("can't get fix\n");
        return -1;
    }
    line_width  = var.xres * var.bits_per_pixel / 8;
    pixel_width = var.bits_per_pixel / 8;
    screen_size = var.xres * var.yres * var.bits_per_pixel / 8;
    fbmem = (unsigned char *)mmap(NULL , screen_size,
            PROT_READ | PROT_WRITE, MAP_SHARED, fd_fb, 0);
    if (fbmem == (unsigned char *)-1) {
        printf("can't mmap\n");
        return -1;
    }
    memset(fbmem, 0, screen_size);
    error = FT_Init_FreeType( &library );
    error = FT_New_Face(library, argv[1], 0, &face);
    slot = face->glyph;
    FT_Set_Pixel_Sizes(face, 24, 0);
    int baseline = 24;
    pen.x = 0 * 64;
    pen.y = (baseline) * 64;
#if 0
    for (i = 0; i < wcslen(wstr1); i++) {
        FT_Set_Transform( face, 0, &pen);
        error = FT_Load_Char(face, wstr1[i], FT_LOAD_RENDER);
        if (error) {
            printf("FT_Load_Char error\n");
            return -1;
        }
        //draw_bitmap(&slot->bitmap, slot->bitmap_left, var.yres - slot->bitmap_top);
        draw_bitmap(&slot->bitmap, slot->bitmap_left, baseline - (slot->bitmap_top - baseline));
        pen.x += slot->advance.x;
        //pen.y += slot->advance.y;

    }
#else
	FT_BBox bbox;
	FT_Glyph  glyph;
	int line_box_ymin = 10000;
	int line_box_ymax = 0;
    for (i = 0; i < wcslen(wstr1); i++) {
        FT_Set_Transform( face, 0, &pen);
        error = FT_Load_Char(face, wstr1[i], FT_LOAD_RENDER);
        if (error) {
            printf("FT_Load_Char error\n");
            return -1;
        }
		FT_Get_Glyph(face->glyph, &glyph);
		FT_Glyph_Get_CBox(glyph, FT_GLYPH_BBOX_TRUNCATE, &bbox);
        printf("bbox.yMin: %d, yMax: %d\n", bbox.yMin, bbox.yMax);      // 以该字符pen.xy为原点坐标的笛卡尔坐标系
		if (line_box_ymin > bbox.yMin && bbox.yMin) {
			line_box_ymin = bbox.yMin;
        }
		if (line_box_ymax < bbox.yMax) {
			line_box_ymax = bbox.yMax;
        }
        draw_bitmap(&slot->bitmap, slot->bitmap_left, baseline - (slot->bitmap_top - baseline));
        pen.x += slot->advance.x;
        //pen.y += slot->advance.y;
    }

    printf("line_box_ymax:%d - line_box_ymin:%d = %d\n",
            line_box_ymax,
            line_box_ymin,
            line_box_ymax - line_box_ymin);
    baseline += (line_box_ymax - line_box_ymin);
    //baseline += baseline;
    pen.x = 0 * 64;
    pen.y = (baseline) * 64;
    for (i = 0; i < wcslen(wstr2); i++) {
        FT_Set_Transform( face, 0, &pen);
        error = FT_Load_Char(face, wstr2[i], FT_LOAD_RENDER);
        if (error) {
            printf("FT_Load_Char error\n");
            return -1;
        }
		FT_Get_Glyph(face->glyph, &glyph);
		FT_Glyph_Get_CBox(glyph, FT_GLYPH_BBOX_TRUNCATE, &bbox);
        printf("bbox.yMin: %d, yMax: %d\n", bbox.yMin, bbox.yMax);      // 以该字符pen.xy为原点坐标的笛卡尔坐标系
		if (line_box_ymin > bbox.yMin) {
			line_box_ymin = bbox.yMin;
        }
		if (line_box_ymax < bbox.yMax) {
			line_box_ymax = bbox.yMax;
        }
        draw_bitmap(&slot->bitmap, slot->bitmap_left, baseline - (slot->bitmap_top - baseline));
        pen.x += slot->advance.x;
        //pen.y += slot->advance.y;
    }
#endif
    return 0;    
}

