local local1 = {}
local local2 = GetCameraDist()
Set2DEffect(true, 0)
LoadMesData("d0207.msg")
ChangeMap(5, 1, 0)
DispExtraCharacter(false)
StopBgm()
local local3 = LoadUnit(20, 50)
local local4 = LoadUnit(20, 51)
SetUnitPos(local4, 0.41, 0.1352, 0.17)
SetUnitMotion(local4, 8)
SetUnitFixMotionFlag(local4, false)
SetUnitPos(local3, 0.3, 0.0078, -0.15)
SetUnitDir(local3, 1)
EventCameraMode()
SetCameraPos(0.36, 0.0078, -0.25)
ChangeCameraDist(130, 1)
WaitCameraDist()
SetUnitPos(0, 0.86, -1.0078, 0.15)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local3)
RegistTalkInfoL("母親", "Mother　", "Mother　", local4, 70)
StopBgm(60)
PlayBgm(14, 0)
SetBgmVolume(127, 180)
Fadein(true, false, 30)
WaitFade()
StartEmotion(local3, 24)
WaitTime(1)
local1.x, local1.y, local1.z = GetUnitPos(local3)
local1.cnt = 10
while local1.cnt > 0 do
  local1.x = local1.x + 0.001
  local1.z = local1.z + 0.001
  SetUnitPos(local3, local1.x, 0.0078, local1.z)
  WaitFrame(1)
  local1.cnt = local1.cnt - 1
end
local1.x, local1.y, local1.z = GetUnitPos(local3)
local1.cnt = 10
while local1.cnt > 0 do
  local1.x = local1.x - 0.001
  local1.z = local1.z - 0.001
  SetUnitPos(local3, local1.x, 0.0078, local1.z)
  WaitFrame(1)
  local1.cnt = local1.cnt - 1
end
local1.x, local1.y, local1.z = GetUnitPos(local3)
local1.cnt = 10
while local1.cnt > 0 do
  local1.x = local1.x + 0.001
  local1.z = local1.z + 0.001
  SetUnitPos(local3, local1.x, 0.0078, local1.z)
  WaitFrame(1)
  local1.cnt = local1.cnt - 1
end
local1.x, local1.y, local1.z = GetUnitPos(local3)
local1.cnt = 10
while local1.cnt > 0 do
  local1.x = local1.x - 0.001
  local1.z = local1.z - 0.001
  SetUnitPos(local3, local1.x, 0.0078, local1.z)
  WaitFrame(1)
  local1.cnt = local1.cnt - 1
end
SetMes(0)
WaitTime(0.5)
EndEmotion(local3)
WaitTime(0.5)
SetMes(1)
WaitTime(0.5)
SetMes(2)
WaitTime(0.5)
SetMes(3)
WaitTime(0.5)
local1.x, local1.y, local1.z = GetUnitPos(local3)
local1.cnt = 10
while local1.cnt > 0 do
  local1.x = local1.x + 0.001
  local1.z = local1.z + 0.001
  SetUnitPos(local3, local1.x, 0.0078, local1.z)
  WaitFrame(1)
  local1.cnt = local1.cnt - 1
end
local1.x, local1.y, local1.z = GetUnitPos(local3)
local1.cnt = 10
while local1.cnt > 0 do
  local1.x = local1.x - 0.001
  local1.z = local1.z - 0.001
  SetUnitPos(local3, local1.x, 0.0078, local1.z)
  WaitFrame(1)
  local1.cnt = local1.cnt - 1
end
SetMes(4)
WaitTime(0.5)
SetMes(5)
WaitTime(0.5)
SetMes(6)
WaitTime(0.5)
WaitTime(0.5)
SetMes(7)
WaitTime(0.5)
WaitTime(0.5)
SetMes(8)
WaitTime(2)
UnloadMesData()
Fadeout(true, false, 1, 30)
StopBgm(180)
WaitFrame(180)
WaitFade()
PartyIn(0, 0)
ChangeCameraDist(local2, 1)
WaitCameraDist()
Set2DEffect(false)
DispExtraCharacter(true)
ChangeScript("/script/event/evt_0208.lbn")
return
