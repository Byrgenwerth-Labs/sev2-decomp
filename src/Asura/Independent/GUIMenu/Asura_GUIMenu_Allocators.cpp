#include "GUIMenu/Asura_GUIMenu_Allocators.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Element_StatusText.h"
#include "GUIMenu/Asura_GUIMenu_Element_FMV.h"
#include "GUIMenu/Asura_GUIMenu_Element_Custom.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Element_Path.h"
#include "GUIMenu/Asura_GUIMenu_Element_Animation.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Button.h"
#include "GUIMenu/Asura_GUIMenu_Widget_CheckBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_AnimatingImage.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Group.h"
#include "GUIMenu/Asura_GUIMenu_Widget_TextListBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Numeric.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ProgressBar.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Slider.h"
#include "GUIMenu/Asura_GUIMenu_Widget_TextBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListView.h"
#include "GUIMenu/Asura_GUIMenu_Widget_DropDown.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Grid.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_ClassFactory.h"















// match: 0x00F6EB40
Asura_GUIMenu_Menu_Page *Asura_GUIMenu_CreateMenuPage()
{
    return new Asura_GUIMenu_Menu_Page;
}


// match: 0x00F6EBF0
Asura_GUIMenu_Root *Asura_GUIMenu_CreateTextElement()
{
    return new Asura_GUIMenu_Element_Text;
}


// match: 0x00F6ECA0
Asura_GUIMenu_Root *Asura_GUIMenu_CreateStatusTextElement()
{
    return new Asura_GUIMenu_Element_StatusText;
}


// match: 0x00F6ED50
Asura_GUIMenu_Root *Asura_GUIMenu_CreateFMV()
{
    return new Asura_GUIMenu_Element_FMV;
}


// match: 0x00F6EE00
Asura_GUIMenu_Root *Asura_GUIMenu_CreateCustom()
{
    return new Asura_GUIMenu_Element_Custom;
}


// match: 0x00F6EEB0
Asura_GUIMenu_Root *Asura_GUIMenu_CreateImageElement()
{
    return new Asura_GUIMenu_Element_Image;
}


// match: 0x00F6EF60
Asura_GUIMenu_Root *Asura_GUIMenu_CreatePathElement()
{
    return new Asura_GUIMenu_Element_Path;
}


// match: 0x00F6F010
Asura_GUIMenu_Root *Asura_GUIMenu_CreateAnimationElement()
{
    return new Asura_GUIMenu_Element_Animation;
}


// match: 0x00F6F0C0
Asura_GUIMenu_Root *Asura_GUIMenu_CreateButtonWidget()
{
    return new Asura_GUIMenu_Widget_Button;
}


// match: 0x00F6F170
Asura_GUIMenu_Root *Asura_GUIMenu_CreateCheckBoxWidget()
{
    return new Asura_GUIMenu_Widget_CheckBox;
}


// match: 0x00F6F220
Asura_GUIMenu_Root *Asura_GUIMenu_CreateAnimImageWidget()
{
    return new Asura_GUIMenu_Widget_AnimatingImage;
}


// match: 0x00F6F2D0
Asura_GUIMenu_Root *Asura_GUIMenu_CreateGroupWidget()
{
    return new Asura_GUIMenu_Widget_Group;
}


// match: 0x00F6F380
Asura_GUIMenu_Root *Asura_GUIMenu_CreateTextListBoxWidget()
{
    return new Asura_GUIMenu_Widget_TextListBox;
}


// match: 0x00F6F430
Asura_GUIMenu_Root *Asura_GUIMenu_CreateNumericWidget()
{
    return new Asura_GUIMenu_Widget_Numeric;
}


// match: 0x00F6F4E0
Asura_GUIMenu_Root *Asura_GUIMenu_CreateProgressBarWidget()
{
    return new Asura_GUIMenu_Widget_ProgressBar;
}


// match: 0x00F6F590
Asura_GUIMenu_Root *Asura_GUIMenu_CreateSliderWidget()
{
    return new Asura_GUIMenu_Widget_Slider;
}


// match: 0x00F6F640
Asura_GUIMenu_Root *Asura_GUIMenu_CreateTextBoxWidget()
{
    return new Asura_GUIMenu_Widget_TextBox;
}


// match: 0x00F6F6F0
Asura_GUIMenu_Root *Asura_GUIMenu_CreateListBoxWidget()
{
    return new Asura_GUIMenu_Widget_ListBox;
}


// match: 0x00F6F7A0
Asura_GUIMenu_Root *Asura_GUIMenu_CreateListViewWidget()
{
    return new Asura_GUIMenu_Widget_ListView;
}


// match: 0x00F6F850
Asura_GUIMenu_Root *Asura_GUIMenu_CreateDropDownWidget()
{
    return new Asura_GUIMenu_Widget_DropDown;
}


// match: 0x00F6F900
Asura_GUIMenu_Root *Asura_GUIMenu_CreateGridWidget()
{
    return new Asura_GUIMenu_Widget_Grid;
}
