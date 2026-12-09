/* Original board I/O excerpt from the archived competition firmware. */
extern void OLED_Init(void);
extern void OLED_Clear(void);

void Oled_Init(void)
{
  OLED_Init();
  OLED_Clear();
}
