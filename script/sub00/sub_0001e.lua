do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0001e.msg")
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)

  local function GetMidpoint(unit1, unit2) -- lines 1011-1025
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, 2))
  local1.Z = local1.Z + -0.25 + 0.5
  DispExtraCharacter(false)
  local1.MIRICA = LoadUnit(20, 2)
  SetUnitPos(local1.MIRICA, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ミリカ ", "Milika　", "Milika　", local1.MIRICA)
  local2, local3, local4 = GetUnitPos(local1.MIRICA)
  local1.HERO_STANDPOS_X = local2 - 0.3
  local1.HERO_STANDPOS_Y = local3
  local1.HERO_STANDPOS_Z = local4 + 0.2
  SetUnitPos(0, local2 - 1, local3, local4 + 0.2)
  SetUnitDir(0, 1)
  SetUnitDir(local1.MIRICA, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.MIRICA)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(local1.MIRICA)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  StartAutoEmotion(local1.MIRICA, 11, 1.5)
  PlaySe(52)
  WaitTime(1.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(60, local2, local3, local4 - 0.2)
  WaitMoveCamera()
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.7)
  MoveUnit(0, local1.HERO_STANDPOS_X, local1.HERO_STANDPOS_Y, local1.HERO_STANDPOS_Z)
  local2, local3, local4 = GetUnitPos(local1.MIRICA)
  local2 = (local2 + local1.HERO_STANDPOS_X) / 2
  local3 = (local3 + local1.HERO_STANDPOS_Y) / 2
  local4 = (local4 + local1.HERO_STANDPOS_Z) / 2
  MoveCamera(90, local2, local3, local4 - 0.2)
  WaitTime(2)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.MIRICA, 0)
  WaitTime(0.5)
  StartAutoEmotion(local1.MIRICA, 5, 0.8)
  PlaySe(55)
  WaitTime(0.8)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(local1.MIRICA, 6, 1)
  PlaySe(41)
  WaitTime(1)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(7)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(8)
    WaitTime(0.5)
    SetMes(9)
    WaitTime(0.5)
    SetMes(10)
    WaitTime(0.5)
    SetMes(11)
    WaitTime(0.5)
    OnGameFlag(401)
    SetQuestID(1)
  else
    SetMes(12)
    WaitTime(0.5)
    SetMes(13)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.MIRICA)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(400)
  UpdateOrderAble(2)
  ChangeMapDefaultPos(47, 0, 0)
  if CheckGameFlag(401) == true then
    ChangeScript("/script/quest/bar_04.lbn")
    return
  else
    ChangeScript("/script/quest/bar_05.lbn")
    return
  end
end
