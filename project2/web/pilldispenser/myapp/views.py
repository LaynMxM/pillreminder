from django.shortcuts import render, redirect
from django.http import JsonResponse, HttpResponseBadRequest
from django.views.decorators.csrf import csrf_exempt
import json
from .models import MedicationSchedule, DoseHistory
from .forms import ScheduleForm
from django.utils import timezone


# ============================
# HOME PAGE (Dashboard)
# ============================
def home(request):
    schedule, created = MedicationSchedule.objects.get_or_create(pk=1)

    form = ScheduleForm(instance=schedule)

    now = timezone.localtime()
    now_hm = now.strftime("%H:%M")

    status_msg = "waiting for your next dose"
    status_mode = "waiting"

    # MORNING
    if schedule.time_morning:
        if now_hm == schedule.time_morning.strftime("%H:%M"):
            if schedule.taken_morning:
                status_msg = "medicine taken, thank you"
                status_mode = "taken"
            else:
                status_msg = "please take your medicine"
                status_mode = "take_now"

    # NOON
    if schedule.time_noon:
        if now_hm == schedule.time_noon.strftime("%H:%M"):
            if schedule.taken_noon:
                status_msg = "medicine taken, thank you"
                status_mode = "taken"
            else:
                status_msg = "please take your medicine"
                status_mode = "take_now"

    # NIGHT
    if schedule.time_night:
        if now_hm == schedule.time_night.strftime("%H:%M"):
            if schedule.taken_night:
                status_msg = "medicine taken, thank you"
                status_mode = "taken"
            else:
                status_msg = "please take your medicine"
                status_mode = "take_now"

    context = {
        "schedule": schedule,
        "form": form,
        "morning_time": schedule.time_morning.strftime("%I:%M %p") if schedule.time_morning else "",
        "noon_time": schedule.time_noon.strftime("%I:%M %p") if schedule.time_noon else "",
        "night_time": schedule.time_night.strftime("%I:%M %p") if schedule.time_night else "",
        "taken_morning": schedule.taken_morning,
        "taken_noon": schedule.taken_noon,
        "taken_night": schedule.taken_night,
        "status_msg": status_msg,
        "status_mode": status_mode,
    }

    return render(request, "myapp/home.html", context)



# ============================
# SETTINGS PAGE (Adjust Time)
# ============================
def settings_page(request):
    schedule, created = MedicationSchedule.objects.get_or_create(pk=1)

    if request.method == "POST":
        old_m = schedule.time_morning
        old_n = schedule.time_noon
        old_e = schedule.time_night

        form = ScheduleForm(request.POST, instance=schedule)
        if form.is_valid():
            new_m = form.cleaned_data['time_morning']
            new_n = form.cleaned_data['time_noon']
            new_e = form.cleaned_data['time_night']

            if new_m != old_m:
                schedule.taken_morning = False
            if new_n != old_n:
                schedule.taken_noon = False
            if new_e != old_e:
                schedule.taken_night = False

            schedule.time_morning = new_m
            schedule.time_noon = new_n
            schedule.time_night = new_e

            schedule.last_update = timezone.now()
            schedule.save()

            return redirect("home")
    else:
        form = ScheduleForm(instance=schedule)

    return render(request, "myapp/settings.html", {"form": form})

# ============================
# HISTORY PAGE
# ============================
def history(request):
    # Lấy 10 bản ghi mới nhất
    logs = DoseHistory.objects.order_by('-when')[:10]

    return render(request, 'myapp/history.html', {
        "logs": logs
    })


# ============================
# API — ESP32 GET SCHEDULE
# ============================
def api_get_schedule(request):
    schedule, _ = MedicationSchedule.objects.get_or_create(pk=1)

    data = {
        "time_morning": schedule.time_morning.strftime("%H:%M"),
        "time_noon": schedule.time_noon.strftime("%H:%M"),
        "time_night": schedule.time_night.strftime("%H:%M"),
        "taken_morning": schedule.taken_morning,
        "taken_noon": schedule.taken_noon,
        "taken_night": schedule.taken_night,
        "last_update": schedule.last_update.isoformat(),
        "server_time": timezone.now().isoformat(),
    }
    return JsonResponse(data)



# ============================
# API — ESP32 UPDATE STATUS
# ============================
@csrf_exempt
def api_update_status(request):

    if request.method != 'POST':
        return HttpResponseBadRequest("POST required")

    try:
        data = json.loads(request.body)
        slot = data.get('slot')
        taken = bool(data.get('taken', False))
    except Exception:
        return HttpResponseBadRequest("Invalid JSON")

    schedule, _ = MedicationSchedule.objects.get_or_create(pk=1)

    if slot == 'morning':
        schedule.taken_morning = taken
    elif slot == 'noon':
        schedule.taken_noon = taken
    elif slot == 'night':
        schedule.taken_night = taken
    else:
        return HttpResponseBadRequest("Unknown slot")

    schedule.save()

    DoseHistory.objects.create(
        slot=slot,
        status="picked" if taken else "missed"
    )

    return JsonResponse({"status": "ok"})
