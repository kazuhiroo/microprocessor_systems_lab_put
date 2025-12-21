/* USER CODE BEGIN WHILE */  
while (1)  
{  
  /* ------- BUTTON - SOFTWARE EDGE DETECTION ---------------------------- */  
  // Check button state  
  b_user_state = HAL_GPIO_ReadPin(USER_Btn_GPIO_Port, USER_Btn_Pin);  
  // If rising edge detected  
  if((b_user_state == GPIO_PIN_SET) && (b_user_state_old == GPIO_PIN_RESET))  
  {  
    // Increment counter (overflow after 3)  
    b_user_cnt = (b_user_cnt >= B_USER_CNT_MAX) ? (0) : (b_user_cnt + 1);  
  }  
  // Remember last button state  
  b_user_state_old = b_user_state;   
/* USER CODE END WHILE */  

/* USER CODE BEGIN 3 */  
}  
/* USER CODE END 3 */  