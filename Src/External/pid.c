#include "pid.h"

// İstenen heading (target_yaw) ile mevcut heading (current_yaw) arasındaki hata açısını hesaplar
int PID(int current_yaw, int target_yaw)
{
    int error_magnitude, error_direction;

    // Açıları 0–359 arasına normalize et
    current_yaw = (current_yaw % 360 + 360) % 360;
    target_yaw  = (target_yaw % 360 + 360) % 360;

    // Mutlak hata büyüklüğü (0–180 arası)
    if (abs(current_yaw - target_yaw) < 180)
        error_magnitude = abs(current_yaw - target_yaw);
    else if (abs(current_yaw - target_yaw) > 180)
        error_magnitude = 360 - abs(current_yaw - target_yaw);
    else
        error_magnitude = 180;

    // Hatanın yönünü (+1 saat yönü, -1 saat yönü tersi)
    if (current_yaw >= 0 && current_yaw <= 180)
    {
        if (current_yaw <= target_yaw && target_yaw <= (current_yaw + 180))
            error_direction = 1;
        else
            error_direction = -1;
    }
    else if (current_yaw > 180 && current_yaw < 360)
    {
        if ((current_yaw - 180) <= target_yaw && target_yaw <= current_yaw)
            error_direction = -1;
        else
            error_direction = 1;
    }

    return error_magnitude * error_direction;
}
