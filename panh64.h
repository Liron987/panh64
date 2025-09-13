#pragma once

u8 b64_to_byte(char ot)
{
    if (ot >= 'A' && ot <= 'Z') return ot - 'A';
    // a = 26 (in b64)
    if (ot >= 'a' && ot <= 'z') return ot - 'a' + 26;
    // 0 = 52 (in b64)
    if (ot >= '0' && ot <= '9') return ot - '0' + 52;
    if (ot == '+') return 62;
    if (ot == '/') return 63;
    
    return 0;
}

Vec panh64 (const char *cns)
{
    Vec hzr = { 0 };
    // נגן מפני העברת מחרוזת ריקה
    if (cns == NULL)
    {
        fprintf(stderr, "%c" ANSI_COLOR_ADOM_BHIR "מחרוזת בסיס 64 ריקה" ANSI_COLOR_RESET "\n\n",
                KST() );
        
        return hzr;
    }
        
    u32 orc_cns = strlen(cns);
    // נוציא ריפוד מהסוף
    while (orc_cns && cns[orc_cns - 1] == '=')
        orc_cns--;
        
    if (cns == 0)
    {
        fprintf(stderr, "%c" ANSI_COLOR_ADOM_BHIR "מחרוזת בסיס 64 לא תקינה" ANSI_COLOR_RESET "\n\n",
                KST() );
        
        return hzr;
    }
    
    
    u32 orc_bitim = orc_cns * 6;
    u32 orc_bytim = (orc_bitim + 7) / 8;
    hzr.mt = calloc(orc_bytim, 1);
    if (hzr.mt == NULL)
    {
        fprintf(stderr, "%c" ANSI_COLOR_ADOM_BHIR "לא הצלחתי לאגור זיכרון עבור מחרוזת פענח64"
                    ANSI_COLOR_RESET "\norc_bytim = %u\n", KST(), orc_bytim);
        
        return hzr;
    }
    
    // פה נספור את הבתים במחרוזת
    u32 mikum_bit = 0;
    for (u32 h = 0; h < orc_cns; h++)
    {
        u8 byte = b64_to_byte(cns[h]);

        for (i32 b = 5; b >= 0; b--) 
        {
            if (byte & (1 << b) )
            {
                // נוודא שאיננו חורגים מהזיכרון המוקצה
                if (mikum_bit / 8 > orc_bytim)
                {
                    fprintf(stderr, "%c" ANSI_COLOR_ADOM_BHIR 
                    "חריגה מגודל הזיכרון שהוקצה למחרוזת הבסיס64 המפוענחת"
                        ANSI_COLOR_RESET "\norc_bytim = %u, mikum_bit / 8 = %i\n", KST(), 
                            orc_bytim, mikum_bit / 8);
                    
                    return hzr;
                }
                hzr.mt[mikum_bit / 8] |= 1 << (7 - (mikum_bit % 8) );
            }
            
            mikum_bit++;
        }
                
    }
    hzr.orc = mikum_bit / 8;
    
    return hzr;
}