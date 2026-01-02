from django.db import models

# Create your models here.
class MedicationSchedule(models.Model):
    """Singleton row lưu 3 thời điểm và trạng thái hôm nay."""
    time_morning = models.TimeField(default="08:00")
    time_noon = models.TimeField(default="13:30")
    time_night = models.TimeField(default="20:00")

    taken_morning = models.BooleanField(default=False)
    taken_noon = models.BooleanField(default=False)
    taken_night = models.BooleanField(default=False)

    last_update = models.DateTimeField(auto_now=True)

    def __str__(self):
        return "Medication Schedule"

class DoseHistory(models.Model):
    """Lưu lịch sử (log) mỗi lần uống / bỏ lỡ."""
    when = models.DateTimeField(auto_now_add=True)
    slot = models.CharField(max_length=10)  # morning/noon/night
    status = models.CharField(max_length=10)  # picked/missed

    def __str__(self):
        return f"{self.when} {self.slot} {self.status}"