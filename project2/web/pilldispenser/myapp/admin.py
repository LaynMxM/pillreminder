from django.contrib import admin
from .models import MedicationSchedule, DoseHistory

admin.site.register(MedicationSchedule)
admin.site.register(DoseHistory)
