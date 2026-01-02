from django import forms
from .models import MedicationSchedule

class ScheduleForm(forms.ModelForm):
    class Meta:
        model = MedicationSchedule
        fields = ['time_morning', 'time_noon', 'time_night']
        widgets = {
            'time_morning': forms.TimeInput(attrs={'type': 'time'}),
            'time_noon': forms.TimeInput(attrs={'type': 'time'}),
            'time_night': forms.TimeInput(attrs={'type': 'time'}),
        }