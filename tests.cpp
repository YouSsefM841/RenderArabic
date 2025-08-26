#include <iostream>
#include <vector>
#include <raylib.h>
#include <harfbuzz/hb.h>
#include<harfbuzz/hb-ft.h>
#include <ft2build.h>
#include FT_FREETYPE_H

#define  SCREEN_WIDTH  1280 
#define  SCREEN_HEIGHT  800 

struct Glyphinfo {
    Texture2D texture;
    int width;
    int height;
    int offsetX;
    int offsetY;
    int advanceX;
    int advanceY;
};

struct ShapedText {
    std::vector<hb_glyph_info_t> GlyphInfo;
    std::vector<hb_glyph_position_t> GlyphPosition;
    std::vector<Glyphinfo> textures;
};


ShapedText ShapeText(std::string& text, hb_font_t* font){
    ShapedText result;
    hb_buffer_t* hbbuffer = hb_buffer_create();

    hb_buffer_add_utf8(hbbuffer,text.c_str(),text.length(),0,-1);

    hb_buffer_set_direction(hbbuffer,HB_DIRECTION_RTL);
    hb_buffer_set_script(hbbuffer,HB_SCRIPT_ARABIC);
    hb_buffer_set_language(hbbuffer,hb_language_from_string("ar",-1));

    hb_shape(font , hbbuffer , NULL , 0);
    unsigned int GlyphCount = 0;
    hb_glyph_info_t* info = hb_buffer_get_glyph_infos(hbbuffer,&GlyphCount);
    hb_glyph_position_t* pos = hb_buffer_get_glyph_positions(hbbuffer,&GlyphCount);
    
    result.GlyphInfo.assign(info, info + GlyphCount);
    result.GlyphPosition.assign(pos, pos + GlyphCount);

    hb_buffer_destroy(hbbuffer);
    return result;
}

void rasterizeShapedArabic(FT_Face ftface , ShapedText& shapedarabic, float startx, float starty){
    float penx = startx;
    float peny = starty;

    for(size_t i = 0 ; i < shapedarabic.GlyphInfo.size(); i++){
        if(FT_Load_Glyph(ftface,shapedarabic.GlyphInfo[i].codepoint, FT_LOAD_DEFAULT)){ std::cout << "Couldn't load Glyph \n";}
        if(FT_Render_Glyph(ftface->glyph,FT_RENDER_MODE_NORMAL)){std::cout << "Couldn't Rasterize Glyph \n";}
        std::vector<unsigned char> tight; //  tightly packed buffer stripped of the padding
        FT_Bitmap bitmap = ftface->glyph->bitmap;
        int w = bitmap.width;
        int h = bitmap.rows;
        int pitch = bitmap.pitch;           
        unsigned char* buf = bitmap.buffer; // original bitmap buffer 
         
        tight.resize(w * h); // resizing the buffer to w*h *1 for grayscale pixel (1byte per pixel ) 
        for (int row = 0 ; row < h; row++){
            unsigned char* SourceRow;
            if(pitch > 0 ){
            SourceRow = buf + row * pitch ;  //  BOS TA7T YA 7ywan LW NSEET EL FORMULA DE BT3ML EH  
            }else{
                SourceRow = buf + (h - 1 - row) * (-pitch); // NFS EL KLAM   
                //we now have a pointer to the first row in the actual original buffer 
                // we want a pointer to the first row in our tightly packed buffer so we can copy the original but only up untill bitmap.width effectivly stripping the padding                 
            
            }
            unsigned char* DestRow = tight.data();
            memcpy(DestRow,SourceRow,w);

        }
        Image image ;
        image.data = tight.data();
        image.height= h;
        image.width = w;
        image.format = PIXELFORMAT_UNCOMPRESSED_GRAYSCALE;
        image.mipmaps = 1;
        Texture2D GlyphTexture = LoadTextureFromImage(image);
       /* 
        // Store glyph information
        GlyphInfo glyphInfo;
        glyphInfo.texture = glyphTexture;
        glyphInfo.width = w;
        glyphInfo.height = h;
        glyphInfo.offsetX = ftface->glyph->bitmap_left;
        glyphInfo.offsetY = ftface->glyph->bitmap_top;
        glyphInfo.advanceX = shapedarabic.GlyphPosition[i].x_advance / 64;
        glyphInfo.advanceY = shapedarabic.GlyphPosition[i].y_advance / 64;
        
        shapedarabic.glyphTextures.push_back(glyphInfo);
      */
}
    }

}
 
/*

 creating an image of what freetype rastrized in ftface->glyph and setting image.data to bitmap.buffer(actual pixels to render) it will result in garbage because free type adds padding ( pitch ) 
 pitch is the number of bytes per row which can be  > width of the buffer because of the padding so we need to copy only the width of the buffer into a packed buffer 
 then point raylib to that tight buffer to draw  which will result in no visual garbage ( hopefully )

if pitch is positive (> 0 ) the order of the rows is stored top -> bottom ( default )
if it is negative then (<0) the order of rows is bottom->top so row0 would be the last row 

suppose 
buf = 0x1000, pitch = 8, h = 3

address:  0x1000 0x1001 0x1002 0x1003 0x1004 0x1005 0x1006 0x1007  0x1008 0x1009 ...
content:  row0bytes (8)                | row1bytes (8)                | row2bytes (8)

THEN

row = 0 -> src_row = buf + 0 * 8 = 0x1000 (start of row0)

row = 1 -> src_row = buf + 1 * 8 = 0x1008 (start of row1)

row = 2 -> src_row = buf + 2 * 8 = 0x1010 (start of row2)




Negative pitch (rows stored bottom→top)

If pitch is negative, FreeType indicates that the stored rows are in reverse vertical order. buf still points to the start of the allocated memory block (the lowest address). If pitch = -8, the bytes in memory are laid out like:

address:  0x1000 ... 0x1007 | 0x1008 ... 0x100F | 0x1010 ... 0x1017
content:  stored row2 (8)    | stored row1 (8)    | stored row0 (8)

src_row = buf + (h - 1 - row) * (-pitch)

row=0 -> src_row = 0x1000 + (3-1-0)*8 = 0x1000 + 16 = 0x1010 (point to stored row0 block at the high end)

row=1 -> src_row = 0x1000 + (3-1-1)*8 = 0x1008

row=2 -> src_row = 0x1000 + (3-1-2)*8 = 0x1000

*/
int main(){

    // window and fps 

    InitWindow(SCREEN_WIDTH , SCREEN_HEIGHT, " I T ");
    SetTargetFPS(60);

    while(!WindowShouldClose()){



        BeginDrawing();
        ClearBackground(RED);
        
        EndDrawing();

    }
    // cleanup memory before quiting 
    
    hb_font_destroy();
    FT_Done_Face();
    FT_Done_FreeType();
    return 0 ;
}