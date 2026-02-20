#include "meteosymbols.h"

#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wreorder"
#include  "mapgdi.h"
#include  "rscapi.h"
#pragma GCC diagnostic pop
#pragma GCC diagnostic pop


int excodes[94][4] = {
{1098,0,1023,1049},
{1099,0,1024,1050},
{130,0,1025,1051},
{131,0,1026,1052},
{132,0,1027,87},
{133,0,1028,88},
{134,0,1029,89},
{135,0,1030,1053},
{136,0,1031,1054},
{137,0,1032,1055},
{138,0,0,1056},
{139,0,0,1045},
{140,0,0,90},
{141,0,0,1057},
{142,0,0,1058},
{143,0,0,1059},
{144,0,0,112},
{145,0,0,113},
{146,0,0,1060},
{147,0,0,114},
{148,0,0,115},
{149,0,0,116},
{150,0,0,91},
{151,0,0,1061},
{152,0,0,1062},
{153,0,0,1063},
{154,0,0,1064},
{155,0,0,1065},
{156,0,0,1066},
{157,0,0,1067},
{158,0,1033,1068},
{159,0,1034,1069},
{1100,0,1035,1070},
{1101,0,1036,1071},
{1102,0,1037,92},
{1103,0,1038,93},
{1104,1016,1039,94},
{1105,1015,1040,95},
{1106,20,1041,96},
{1107,22,43,97},
{1108,21,44,98},
{1109,16,45,99},
{1110,19,46,100},
{1111,23,47,101},
{1112,23,48,1043},
{1113,23,49,1072},
{1114,23,50,1073},
{1115,23,51,1074},
{1116,23,52,1075},
{1117,23,53,1076},
{1118,23,54,1077},
{1119,17,55,1078},
{1120,17,56,1079},
{1121,17,57,1080},
{1122,17,58,1044},
{1123,17,59,1081},
{1124,17,60,1082},
{1125,17,61,1083},
{1126,17,62,1084},
{1127,0,63,1085},
{1128,102,64,1086},
{1129,86,65,1087},
{1130,1045,66,117},
{1131,1053,67,118},
{1132,1043,68,102},
{1133,0,1034,103},
{1134,97,1041,104},
{1135,1048,69,105},
{1136,1063,70,106},
{1137,1051,71,107},
{1138,1057,72,111},
{1139,0,73,108},
{1140,0,74,109},
{1141,0,75,110},
{1142,110,76,119},
{1143,0,77,120},
{1144,0,78,121},
{1145,0,79,122},
{1146,0,80,123},
{1147,1006,81,124},
{1148,1007,82,125},
{1149,1009,83,126},
{1150,1011,84,127},
{1151,0,85,128},
{1152,1010,1042,129},
{1153,0,97,1089},
{0,0,1043,1090},
{0,0,1044,1091},
{0,0,102,1092},
{0,0,86,1093},
{0,0,1045,1094},
{0,0,1046,1095},
{0,0,1047,1096},
{0,0,1048,1097}};

double H2 = 3180.;
double METEO_SYMBOL_SCALE = 0.5;

int getMeteoSymbolExcode(int type, char c){
//    return 0;
  int excode = excodes[c - '!'][type - 2];
  return excode;
}



char* substituteMeteoSymbols(const char* source, HRSC hrsc){
    IMGVECTOREX* imgVectorEx = (IMGVECTOREX*) source;
    int posH0 = imgVectorEx->PosH;
    int posV0 = imgVectorEx->PosV;
    char* pos = (char*)&(imgVectorEx->Desc);
    int sumLength = sizeof(IMGVECTOREX) - sizeof(IMGPOLYDESC);
//    char** descs = new char*[imgVectorEx->Count];
    char** descs = new char*[1024];
    int n = 0;
    for (int j = 0; j < imgVectorEx->Count; ++j){
        IMGPOLYDESC* desc = (IMGPOLYDESC*) pos;
        char* pos_parm = (char*)&(desc->Parm);
        char* pos_count = pos_parm + desc->Length;
        int count = (int) *pos_count;
        int old_length = sizeof(IMGPOLYDESC) - sizeof(desc->Parm) + desc->Length + sizeof(IMGVECTPOINT) *  (count - 1);
        char* desc1_c;
        if (desc->Image != IMG_VECTORTEXT){
           sumLength += old_length;
           desc1_c = new char[old_length];
           memcpy(desc1_c, pos, old_length);
           descs[n] = desc1_c;
           ++n;
        } else {
           IMGVECTORTEXT* imgVectorText = (IMGVECTORTEXT*) &(desc->Parm);
           ULONG color = imgVectorText->Text.Color;

           unsigned char type = imgVectorText->Text.Type;
           int excode = 0;
           if ((type > 1) && (type < 6)){
             char c = imgVectorText->Title[0];
             excode = getMeteoSymbolExcode(type, c);
           }

           if (excode != 0){
              char* pos_points = pos_count + sizeof(desc->Count);
              IMGVECTPOINT* points = (IMGVECTPOINT*) pos_points;
              IMGVECTPOINT p0 = points[0];
              IMGVECTPOINT p1 = points[1];
              ULONG h = imgVectorText->Text.Height;
              double scale = METEO_SYMBOL_SCALE * h / H2;
              int dx = (p0.Hor + p1.Hor) / 2;
              int dy = p0.Ver - h / 2;

              long int incode = mapGetRscObjectCodeByNumber(hrsc, excode,4);
              const char* param1 = mapGetRscObjectParameters(hrsc, incode);
              IMGVECTOREX* imgVector = (IMGVECTOREX*) param1;
              int posH = imgVector->PosH;
              int posV = imgVector->PosV;
              char* pos1 = (char*)&(imgVector->Desc);
              for (int m = 0; m < imgVector->Count; ++m){
                IMGPOLYDESC* desc0 = (IMGPOLYDESC*) pos1;
                char* pos_parm0 = (char*)&(desc0->Parm);

                char* pos_count0 = pos_parm0 + desc0->Length;
                int count0 = (int) *pos_count0;
                int new_length = sizeof(IMGPOLYDESC) - sizeof(ULONG) + desc0->Length + sizeof(IMGVECTPOINT) *  (count0 - 1);

                desc1_c = new char[new_length];
                memcpy(desc1_c, pos1, new_length);
                pos1 += new_length;

                sumLength += new_length;
                descs[n] = desc1_c;
                ++n;

                IMGPOLYDESC* desc1 = (IMGPOLYDESC*) desc1_c;
                char* pos_parm1 = (char*)&(desc1->Parm);
                ((IMGSQUARE*) pos_parm1)->Color = color;
                if (desc1->Image != IMG_SQUARE) {
                    ((IMGLINE*) pos_parm1)->Thick *= scale;
                }

                char* pos_count1 = pos_parm1 + desc0->Length;
                int count1 = (int) *pos_count1;

                char* pos_points1 = pos_count1 + sizeof(desc1->Count);
                IMGVECTPOINT* points1 = (IMGVECTPOINT*) pos_points1;
                switch (desc1->Type) {
                case VT_SQUARE:
                case VT_LINE:
                case VT_TEXT:
                case VT_STEXT:{
                    for (int j = 0; j<count1; ++j){
                      IMGVECTPOINT* p = points1 + j;
                      p->Hor = (int)(p->Hor * scale) + dx;
                      p->Ver = (int)(p->Ver * scale) + dy;
                    }
                    break;
                }
                case VT_ROUND:
                case VT_CIRCLE:
                case VT_ELLIPSE:
                case VT_OVAL:{
                    IMGVECTPOINT* p = points1;
                    p->Hor = (int)((p->Hor - posH) * scale) + dx + posH0;
                    p->Ver = (int)((p->Ver - posV) * scale) + dy + posV0;
                    break;
                }
                case VT_ARC:
                case VT_PIE:
                case VT_ARC_REVERT:{
                    for (int j = 0; j<count1; ++j){
                      IMGVECTPOINT* p = points1 + j;
                      if (j != 1) {
                        p->Hor = (int)((p->Hor - posH) * scale) + dx + posH0;
                        p->Ver = (int)((p->Ver - posV) * scale) + dy + posV0;
                      } else {
                        p->Hor *= scale;
                        p->Ver *= scale;
                      }
                    }
                    break;
                }
                }

              }
           } else {
              sumLength += old_length;
              desc1_c = new char[old_length];
              memcpy(desc1_c, pos, old_length);

              if (type == 3) {
                  IMGPOLYDESC* desc1 = (IMGPOLYDESC*) desc1_c;
                  IMGVECTORTEXT* imgVectorText1 = (IMGVECTORTEXT*) &(desc1->Parm);
                  char c = imgVectorText1->Title[0];
                  if (c == 'A') {
                    imgVectorText1->Title[0] = 'H';
                  } else
                  if (c == 'C') {
                    imgVectorText1->Title[0] = 'X';
                  } else
                  if (c == 'D') {
                    imgVectorText1->Title[0] = 'T';
                  }
              }

              descs[n] = desc1_c;
              ++n;
           }
        }
        pos += old_length;
    }
    char* dest = new char[sumLength];
    memcpy(dest, source, sizeof(IMGVECTOREX) - sizeof(IMGPOLYDESC));
    IMGVECTOREX* imgVectorEx1 = (IMGVECTOREX*) dest;
    imgVectorEx1->Length = sumLength;

    pos = (char*)&(imgVectorEx1->Desc);
    imgVectorEx1->Count = n;
    for (int j = 0; j < n; ++j){
        char* desc1_c = descs[j];
        IMGPOLYDESC* desc1 = (IMGPOLYDESC*) desc1_c;
        char* pos_parm = (char*)&(desc1->Parm);
        char* pos_count = pos_parm + desc1->Length;
        int count = (int) *pos_count;
        int length = sizeof(IMGPOLYDESC) - sizeof(ULONG) + desc1->Length + sizeof(IMGVECTPOINT) *  (count - 1);
        memcpy(pos, desc1_c, length);
        delete[] desc1_c;
        pos += length;
    }
    delete[] descs;

    return dest;
}

