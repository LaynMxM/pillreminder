from django.urls import path
from . import views

urlpatterns = [
    path('', views.home, name='home'),
    path('settings/', views.settings_page, name='settings'),
    path('history/', views.history, name='history'),

    path('api/schedule/', views.api_get_schedule, name='api_schedule'),
    path('api/update_status/', views.api_update_status, name='api_update_status'),
]
