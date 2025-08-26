/* *** Some Naming Conventions That I Decided To Follow And Not Always stick to for some reason if a variable is more than one Word Each Word Will Start With A capital letter  ***  */
#include <iostream>
#include <vector>
#include <raylib.h>
#define ScreenWidth 1280
#define ScreenHeight 800
int CurrentSeq = 0;


struct AnimationText{
    // animation 
    std::string FullText;
    float timer; // for animation when time accumlates enough  delay   
    float delay = 0.07 ; // for animation  dev set value for how fast we wanna display animation for each text relative to delta between frames 
    int vischars=0; // how many charachters have we rendered so far ?  
    bool IsActive = false;  // is this activly rendered ? 
    bool IsComplete = false; // are we done displaying the full string ? 
    int SeqNum; // the sequence of when this text should be displayed 

    // properties 
    Vector2 position; // where is the text rendered object {x,y} axis 
    Color color; 
    int fontsize;
};



void InitializeText(std::vector<AnimationText>& TextCollection, std::string text , int sequence ,int FontSize = 30,Color color = WHITE, Vector2 position = {100,100}){ // initialize Animation text struct props and set fulltext to text provided
    AnimationText NewString;
    NewString.FullText = text;
    NewString.SeqNum = sequence;
    NewString.timer = 0.0f;
    NewString.vischars = 0;
    NewString.IsActive = (sequence == 0);
    NewString.IsComplete = false;
    NewString.position = position;  // will be our box container center position of y and x of maybe 50 inside the container 
    NewString.color = color;            
    NewString.fontsize = FontSize;  
    TextCollection.push_back(NewString);

};

void UpdateTextAnimation(std::vector<AnimationText>& TextCollection){
    float dt = GetFrameTime();
    
    for(AnimationText& text : TextCollection){
        if(text.SeqNum == CurrentSeq && text.IsActive ){ // if a text is inactive  or  not its turn in the sequence 
            text.timer+= dt;
            while(text.timer >= text.delay && !text.IsComplete ){
                text.timer-= text.delay;
                text.vischars++;
            }
            if (text.vischars >= text.FullText.length()){
                text.IsComplete = true;
                
                std::cout << "\nDone Updating Text : " << text.FullText << "\nAnd Printed up untill : (Hopefully the end)\n" << text.FullText.substr(0,text.vischars)<< "\n and moving on on space press" <<std::endl;

            }
            if(text.IsComplete && (!IsKeyDown(KEY_SPACE))){
                std::cout << "\n Press space to proceed\n\n"; // the text is done showing but space  wasn't pressed 

            }if(text.IsComplete && IsKeyPressed(KEY_SPACE)) {
                
                text.IsActive = false; // deactivate complete text ;
                bool FoundNext =  false;
                while(!FoundNext && CurrentSeq < 1000){
                    CurrentSeq++;
                    // look for the next element and activate it if not found increase current seq untill found
                    for(AnimationText& next : TextCollection) { // is there any textsequence number that is equal to our current sequence after the increment ?
                        if(next.SeqNum == CurrentSeq){ // activate it
                            next.IsActive = true; 
                            FoundNext = true;
                            break;
                        }
                    }   
                }// no sequence number matches our current seq which has excedeed 1000
                if(!FoundNext){ 
                    std::cout << "Something is Wrong LoL" << std::endl;
                }
            }
            

        };
        
    };
}

void RenderTextAnimation(std::vector<AnimationText>& TextCollection){
    for(AnimationText& text : TextCollection){
        if(!text.IsActive){continue;} 
        std::string RenderText = text.FullText.substr(0,text.vischars);
        DrawText(RenderText.c_str(),text.position.x , text.position.y, text.fontsize, text.color);
    }
}

int main(){
    SetTargetFPS(60);
    std::vector<AnimationText> CollectionOfText;
    InitWindow(ScreenWidth,ScreenHeight," The Mind ");
    InitializeText(CollectionOfText,"السلام عليكم لقد قال وقيل ويقولون ولكن   ! \n",0);
    InitializeText(CollectionOfText,"Hello , This is a mark For the Unfortunate End  of GREATNESS  ! \n",1);
    InitializeText(CollectionOfText,"Hello , This is a mark For the Unfortunate End  of GREATNESS  ! \n",3);
    
    while(!WindowShouldClose()){
        // Update Stuff Before rendring them in the canvas below 
        UpdateTextAnimation(CollectionOfText);     

        BeginDrawing();                     
        ClearBackground(RED);           
        RenderTextAnimation(CollectionOfText);
        EndDrawing();    
    }
    CloseWindow();      
    return 0;
    
}