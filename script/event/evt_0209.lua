StopBgm()
ChangeCameraDist(160)
LoadMesData("d0209.msg")
local local1 = LoadUnit(1, 19)
local local2 = LoadUnit(2, 1)
local local3 = SearchUnitID(20, 35)
local local4, local5, local6 = GetUnitPos(0)
SetUnitPos(local1, local4, local5, local6 + 0.03)
SetUnitPos(local2, local4 - 0.03, local5, local6)
RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local2)
RegistTalkInfoL("受付", "Receptionist　", "Receptionist　", local3)
SetUnitDir(local1, 2)
SetUnitDir(local2, 2)
local local7 = 20
local local8, local9, local10 = GetUnitPos(local1)
local local11 = local8
local local12 = local9
local local13 = local10 + 0.3
local local14, local15, local16 = GetUnitPos(local2)
local local17 = local14 - 0.3
local local18 = local15
local local19 = local16
while local7 > 0 do
  local local20 = (20 - local7) / 20
  local local21, local22, local23
  local21 = local8 + (local11 - local8) * local20
  local22 = local9 + (local12 - local9) * local20
  local23 = local10 + (local13 - local10) * local20
  SetUnitPos(local1, local21, local22, local23)
  local21 = local14 + (local17 - local14) * local20
  local22 = local15 + (local18 - local15) * local20
  local23 = local16 + (local19 - local16) * local20
  SetUnitPos(local2, local21, local22, local23)
  local7 = local7 - VPF()
  Pass()
end
SetUnitDir(0, 2)
SetUnitDir(local1, 2)
SetUnitDir(local2, 2)
SetMes(0)
WaitTime(0.5)
SetMes(1)
WaitTime(0.5)
StartEmotion(local3, 10)
WaitTime(2)
EndEmotion(local3)
SetMes(2)
WaitTime(0.5)
SetMes(3)
WaitTime(0.5)
StartEmotion(local2, 10)
WaitTime(1.5)
EndEmotion(local2)
SetMes(4)
WaitTime(0.5)
SetMes(5)
WaitTime(0.5)
StartEmotion(local2, 4)
WaitTime(2)
EndEmotion(local2)
StartEmotion(0, 10)
WaitTime(2)
EndEmotion(0)
SetUnitDir(0, 0)
SetMes(6)
WaitTime(0.5)
StartEmotion(local1, 4)
WaitTime(0.5)
EndEmotion(local1)
SetMes(7)
WaitTime(0.5)
SetGameProgress(205)
UnloadMesData()
Fadeout(true, false, 0, 30)
WaitFade()
ChangeCameraDist(136)
WaitTime(0.5)
PartyIn(0, 0)
CharCameraMode(0)
UnloadUnit(local1)
UnloadUnit(local2)
Fadein(true, true)
WaitFade()
PlayBgm(2)
