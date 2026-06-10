/**
  ******************************************************************************
  * @file       bsp_i2c_oled.c
  * @author     embedfire
  * @version     V1.0
  * @date        2025
  * @brief      128*64鐐归樀鐨凮LED鏄剧ず灞忛┍鍔ㄦ枃浠讹紝浠呴€傜敤浜嶴D1306椹卞姩IIC閫氫俊鏂瑰紡鏄剧ず灞?
  ******************************************************************************
  * @attention
  *
  * 瀹為獙骞冲彴  锛氶噹鐏?STM32F103C8T6-STM32寮€鍙戞澘 
  * 璁哄潧      锛歨ttp://www.firebbs.cn
  * 瀹樼綉      锛歨ttps://embedfire.com/
  * 娣樺疂      锛歨ttps://yehuosm.tmall.com/
  *
  ******************************************************************************
  */
  
#include "oled/bsp_i2c_oled.h"
#include "i2c/bsp_i2c.h"


/**
  * @brief  妫€娴婭2C璁惧鏄惁瀛樺湪
  * @param  slave_addr锛?浣岻2C璁惧鍦板潃
  * @retval SUCCESS 琛ㄧず璁惧瀛樺湪锛孍RROR 琛ㄧず璁惧涓嶅瓨鍦?
  */
ErrorStatus OLED_CheckDevice(uint8_t slave_addr)
{
    uint8_t dummy = 0;
    
    // 妫€娴嬮€氫俊
    if (HAL_I2C_Master_Transmit(&hi2c1, (slave_addr << 1), &dummy, 0, IIC_TIMEOUT) == HAL_OK)
    {
        return SUCCESS;
    }
    
    return ERROR;
}

/**
  * @brief  鍐欏叆鍗曞瓧鑺傛暟鎹埌 OLED锛堝彲浠ユ槸鍛戒护鎴栨暟鎹級
  * @param  cmd: 鍐欏叆妯″紡锛屽彇鍊间负 OLED_WR_CMD锛堝啓鍛戒护锛夋垨 OLED_WR_DATA锛堝啓鏁版嵁锛?
  * @param  byte: 闇€瑕佸啓鍏ョ殑鍏蜂綋鏁版嵁鎴栧懡浠ゅ瓧鑺?
  * @retval SUCCESS 琛ㄧず鍐欏叆鎴愬姛锛孍RROR 琛ㄧず鍐欏叆澶辫触
  */
ErrorStatus OLED_WriteByte(uint8_t cmd, uint8_t byte)
{
    uint8_t buf[2] = {cmd, byte};  // 鍏堟斁鎺у埗瀛楄妭锛屽啀鏀捐鍐欑殑鏁版嵁锛屽舰鎴?瀛楄妭鍙戦€佹暟鎹寘

    // 閫氳繃I2C涓绘満鍙戦€佹暟鎹寘缁橭LED璁惧锛屽湴鍧€宸︾Щ1浣嶄负7浣嶅湴鍧€鏍煎紡锛屽彂閫?涓瓧鑺傦紝瓒呮椂涓篒IC_TIMEOUT
    if (HAL_I2C_Master_Transmit(&hi2c1, OLED_SLAVER_ADDR << 1, buf, 2, IIC_TIMEOUT) == HAL_OK)
        return SUCCESS;            // 鍙戦€佹垚鍔燂紝杩斿洖鎴愬姛鐘舵€?

    // 鍙戦€佸け璐ワ紝鎵撳嵃閿欒淇℃伅锛屾柟渚胯皟璇?
    return ERROR;                  // 杩斿洖澶辫触鐘舵€?
}

/**
  * @brief  鍚?OLED 鍐欏叆澶氫釜瀛楄妭锛堝寘鎷懡浠ゅ瓧鑺傚拰鏁版嵁瀛楄妭锛?
  * @param  cmd: 鍐欏叆妯″紡锛屽彇鍊间负 OLED_WR_CMD锛堝啓鍛戒护锛夋垨 OLED_WR_DATA锛堝啓鏁版嵁锛?
  * @param  buffer: 鎸囧悜闇€瑕佸啓鍏ョ殑鏁版嵁缂撳啿鍖烘寚閽?
  * @param  num: 瑕佸啓鍏ョ殑鏁版嵁瀛楄妭鏁?
  * @retval SUCCESS 琛ㄧず鍐欏叆鎴愬姛锛孍RROR 琛ㄧず鍐欏叆澶辫触
  */
ErrorStatus OLED_WriteBuffer(uint8_t cmd, const uint8_t *buffer, uint32_t num)
{
    // 鏈€澶?56瀛楄妭锛屽彲鏍规嵁瀹為檯OLED闄愬埗璋冩暣
    uint8_t buf[256];
    if(num > sizeof(buf) - 1)
    {
        return ERROR;
    }

    buf[0] = cmd;                 // 绗竴涓瓧鑺備负鍛戒护鎴栨暟鎹爣璇?
    memcpy(&buf[1], buffer, num);  // 灏嗗疄闄呮暟鎹鍒跺埌buf鏁扮粍锛屼粠绗簩涓瓧鑺傚紑濮嬪瓨鏀?

    // 閫氳繃I2C鍙戦€佹暟鎹粰OLED锛屽彂閫侀暱搴︿负num+1瀛楄妭
    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(&hi2c1, OLED_SLAVER_ADDR << 1, buf, num + 1, IIC_TIMEOUT);

    if (status == HAL_OK)
        return SUCCESS;          // 鍙戦€佹垚鍔熻繑鍥炴垚鍔熺姸鎬?

    // 鍙戦€佸け璐ワ紝鎵撳嵃璋冭瘯淇℃伅
    return ERROR;                // 杩斿洖澶辫触鐘舵€?
}

/**
  * @brief  璁剧疆 OLED 鏄剧ず鐨勫厜鏍囦綅缃?
  * @param  y锛氶〉鍦板潃锛岃寖鍥?0~7锛屽搴?OLED 鐨勮锛堟瘡椤?鍍忕礌楂橈級
  * @param  x锛氬垪鍦板潃锛岃寖鍥?0~127锛屽搴?OLED 鐨勫垪浣嶇疆
  * @retval 鏃?
  */
void OLED_SetPos(uint8_t y, uint8_t x)
{
    // 鏋勯€犱笁涓懡浠ゅ瓧鑺傝缃?OLED 鏄剧ず璧峰鍦板潃
    uint8_t pos_buf[3] = {
        0xB0 + y,               	// 璁剧疆椤靛湴鍧€鍛戒护锛?xB0 鏄〉鍦板潃璧峰锛屽悗鍔犻〉鐮?
        ((x & 0xF0) >> 4) | 0x10, // 璁剧疆鍒楀湴鍧€楂?浣?+ 0x10 (鍒楀湴鍧€楂?浣嶈捣濮嬪懡浠?
        (x & 0x0F)              	// 璁剧疆鍒楀湴鍧€浣?浣?
    };

    // 閫氳繃鍐欏懡浠ゆ柟寮忓皢浣嶇疆鍛戒护鍙戦€佺粰 OLED锛?瀛楄妭
    OLED_WriteBuffer(OLED_WR_CMD, pos_buf, sizeof(pos_buf));
}

/**
  * @brief  濉厖鏁翠釜灞忓箷
  * @param  fill_data: 瑕佸～鍏呯殑鏁版嵁锛?x00 鍏ㄩ粦锛?xFF 鍏ㄤ寒绛夛級
  * @retval 鏃?
  */
void OLED_Fill(uint8_t fill_data)
{
    uint8_t data_buffer_temp[128] = {0};
    // 灏嗘暟缁勭殑128涓瓧鑺傚叏閮ㄨ缃负 fill_data锛屽噯澶囧啓鍏ユ暣琛屾暟鎹?
    memset(data_buffer_temp, fill_data, 128);

    // OLED鍏辨湁8椤碉紝姣忛〉128鍒楋紝寰幆閫愰〉鍐欏叆鏁版嵁
    for(uint8_t m = 0; m < 8; m++)
    {
        OLED_SetPos(m, 0); // 璁剧疆鍏夋爣浣嶇疆鍒扮m椤电0鍒?
        OLED_WriteBuffer(OLED_WR_DATA, data_buffer_temp, OLED_ARRAY_SIZE(data_buffer_temp)); // 鍐欏叆鏁撮〉鏁版嵁
    }
}

/**
  * @brief  娓呭睆鍑芥暟
  * @param  鏃?
  * @retval 鏃?
  * @note   璋冪敤 OLED_Fill(0x00) 灏嗗睆骞曟墍鏈夊儚绱犲叏閮ㄥ叧闂紝杈惧埌娓呭睆鏁堟灉
  */
void OLED_ShowBitmapPages(uint8_t x, uint8_t page, const uint8_t *bitmap, uint8_t width, uint8_t pages)
{
    uint8_t page_index;
    uint8_t write_width;
    uint8_t write_pages;
    uint8_t src_width;

    if ((bitmap == NULL) || (x > 127U) || (page > 7U) || (width == 0U) || (pages == 0U))
    {
        return;
    }

    src_width = width;
    write_width = width;
    write_pages = pages;

    if (((uint16_t)x + write_width) > 128U)
    {
        write_width = 128U - x;
    }

    if (((uint16_t)page + write_pages) > 8U)
    {
        write_pages = 8U - page;
    }

    for (page_index = 0; page_index < write_pages; page_index++)
    {
        OLED_SetPos(page + page_index, x);
        OLED_WriteBuffer(OLED_WR_DATA, &bitmap[(uint16_t)page_index * src_width], write_width);
    }
}

void OLED_CLS(void)
{
    OLED_Fill(0x00);  // 濉厖 0x00锛屾墍鏈夊儚绱犵偣鐏紝娓呯┖灞忓箷鏄剧ず鍐呭
}

/**
  * @brief  OLED鍏ㄥ睆鐐逛寒鍑芥暟
  * @param  鏃?
  * @retval 鏃?
  * @note   璋冪敤 OLED_Fill(0xFF) 灏嗗睆骞曟墍鏈夊儚绱犲叏閮ㄧ偣浜紝鏄剧ず鍏ㄧ櫧
  */
void OLED_FillFull(void)
{
    OLED_Fill(0xFF);  // 濉厖 0xFF锛屾墍鏈夊儚绱犵偣浜紝灞忓箷浜弧
}

/**
  * @brief  OLED 鍒濆鍖?
  * @param  鏃?
  * @retval 鏃?
  */
void OLED_Init(void)
{
    HAL_Delay(100);  // 寤舵椂淇濊瘉鐢垫簮绋冲畾

    while (OLED_CheckDevice(OLED_SLAVER_ADDR) != SUCCESS);

		/* 鎺у埗鏄剧ず */
		OLED_WriteByte(OLED_WR_CMD,0xAE);//璁剧疆鏄剧ず鎵撳紑/鍏抽棴(AFh/AEh)

		/* 鎺у埗鍐呭瓨瀵诲潃妯″紡 */
		OLED_WriteByte(OLED_WR_CMD,0x20);//璁剧疆鍐呭瓨瀵诲潃妯″紡(20h)
		OLED_WriteByte(OLED_WR_CMD,0x02);//00b锛屾按骞冲鍧€妯″紡;01b锛屽瀭鐩村鍧€妯″紡;10b锛岄〉闈㈠鍧€妯″紡(RESET);11锛屾棤鏁?

		/* 椤佃捣濮嬪湴鍧€ */ 
		OLED_WriteByte(OLED_WR_CMD,0xB0);//璁剧疆椤甸潰瀵诲潃妯″紡鐨勯〉闈㈣捣濮嬪湴鍧€锛?-7(B0-B7)(PAGE0-PAGE7)

		/* COM杈撳嚭鎵弿鏂瑰悜 */
		OLED_WriteByte(OLED_WR_CMD,0xA1);//璁剧疆宸﹀彸鏂瑰悜锛?xA1姝ｅ父 0xA0宸﹀彸鍙嶇疆
		OLED_WriteByte(OLED_WR_CMD,0xC8);//璁剧疆涓婁笅鏂瑰悜锛?xC8姝ｅ父 0xC0涓婁笅鍙嶇疆

		/* 椤靛唴鍒楄捣濮嬪湴鍧€ */
		OLED_WriteByte(OLED_WR_CMD,0x00);//璁剧疆鍒楀湴鍧€浣庝綅0-7
		OLED_WriteByte(OLED_WR_CMD,0x10);//璁剧疆鍒楀湴鍧€楂樹綅0-F(10h-1Fh) 鍒楀簭鍙?鍒楀湴鍧€浣庝綅*鍒楀湴鍧€楂樹綅(鏈€楂樹綅涓嶅弬涓庝箻绉?

		/* 椤靛唴琛岃捣濮嬪湴鍧€ */
		OLED_WriteByte(OLED_WR_CMD,0x40);//璁剧疆璧峰琛屽湴鍧€

		/* 璁剧疆瀵规瘮搴?*/
		OLED_WriteByte(OLED_WR_CMD,0x81);//璁剧疆瀵规瘮搴︽帶鍒跺瘎瀛樺櫒(81h)
		OLED_WriteByte(OLED_WR_CMD,0xff);//0x00~0xff

		/* 璁剧疆鏄剧ず鏂瑰悜 */
		OLED_WriteByte(OLED_WR_CMD,0xA1);//灏嗗垪鍦板潃0鏄犲皠鍒癝EG0(A0h)/灏嗗垪鍦板潃127鏄犲皠鍒癝EG0(A1h)
		OLED_WriteByte(OLED_WR_CMD,0xA6);//璁剧疆姝ｅ父鏄剧ず(A6h)/鍊掕浆鏄剧ず(A7h)

		/* 璁剧疆澶氳矾澶嶇敤鐜?*/
		OLED_WriteByte(OLED_WR_CMD,0xA8);//澶氳矾澶嶇敤鐜?A8h)
		OLED_WriteByte(OLED_WR_CMD,0x3F);//(1 ~ 64)

		/* 鍏ㄥ睆鏄剧ず */
		OLED_WriteByte(OLED_WR_CMD,0xA4);//璁剧疆鏁翠釜鏄剧ず鎵撳紑/鍏抽棴(A4鎭㈠鍒癛AM鍐呭鏄剧ず,杈撳嚭閬靛惊RAM鍐呭/A5鍏ㄥ睆鏄剧ず,杈撳嚭蹇界暐RAM鍐呭)

		/* Set display offset */
		OLED_WriteByte(OLED_WR_CMD,0xd3);//璁剧疆鏄剧ず鍋忕Щ閲?D3h)
		OLED_WriteByte(OLED_WR_CMD,0x00);

		/* 璁剧疆鏄剧ず鏃堕挓鍒嗛姣?鎸崱鍣ㄩ鐜?*/
		OLED_WriteByte(OLED_WR_CMD,0xD5);//璁剧疆鏄剧ず鏃堕挓鍒嗛姣?鎸崱鍣ㄩ鐜?
		OLED_WriteByte(OLED_WR_CMD,0xf0);//璁惧畾鍒嗗壊姣?

		/* 璁剧疆棰勫厖鏈?*/
		OLED_WriteByte(OLED_WR_CMD,0xD9);//璁剧疆棰勫厖鏈?
		OLED_WriteByte(OLED_WR_CMD,0x22);

		/* 璁剧疆com寮曡剼纭欢閰嶇疆 */
		OLED_WriteByte(OLED_WR_CMD,0xDA);//璁剧疆com寮曡剼纭欢閰嶇疆
		OLED_WriteByte(OLED_WR_CMD,0x12);

		/* 璁剧疆VCOMH鍙栨秷閫夋嫨绾у埆 */
		OLED_WriteByte(OLED_WR_CMD,0xDB);//璁剧疆VCOMH鍙栨秷閫夋嫨绾у埆
		OLED_WriteByte(OLED_WR_CMD,0x20);//0x20,0.77xVcc

		OLED_WriteByte(OLED_WR_CMD,0x8D);//璁剧疆DC-DC浣胯兘
		OLED_WriteByte(OLED_WR_CMD,0x14);

		/* 鏄剧ず鎵撳紑 */
		OLED_WriteByte(OLED_WR_CMD,0xAF);//璁剧疆鏄剧ず鎵撳紑/鍏抽棴(AFh/AEh)

		OLED_CLS();     // 鍒濆鍖栧畬鎴愬悗娓呭睆锛岀‘淇濆睆骞曞叏榛戯紝娓呴櫎娈嬬暀鏄剧ず鍐呭
		
}

/*********************************************END OF FILE**********************/

