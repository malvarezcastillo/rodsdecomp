Fadeout(true, true, 0, 60)
WaitFade()
if CheckGameFlag(422) == true then
  ChangeMap(5, 0, 0)
end
do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 999-1006
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local local3, local4, local5
  DispExtraCharacter(false)
  local1.VISERUK = LoadUnit(3, 5, 0)
  SetUnitPos(0, 0.1076, 0.0078, -0.4687)
  SetUnitPos(local1.VISERUK, 0.4004, 0.0078, -0.8873)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  EventCameraMode()
  local3, local4, local5 = GetMidpoint(0, local1.VISERUK)
  SetCameraPos(local3, local4, local5 + -0.25)
  LoadMesData("s0061.msg")
  SetUnitDir(0, 2)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.VISERUK)
  DispExtraCharacter(true)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  OnGameFlag(1180)
  Fadein(true, true, 60)
  WaitFade()
end
