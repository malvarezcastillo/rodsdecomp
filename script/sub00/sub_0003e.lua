do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0003e.msg")
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)

  local function GetMidpoint(unit1, unit2) -- lines 1009-1023
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, 28))
  local1.Z = local1.Z + -0.25 + 0.5
  DispExtraCharacter(false)
  local1.RONNY = LoadUnit(20, 28)
  SetUnitPos(local1.RONNY, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ロニー ", "Roni　", "Roni　", local1.RONNY)
  local2, local3, local4 = GetUnitPos(local1.RONNY)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.RONNY, 0)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.RONNY)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(local1.RONNY)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.RONNY, 2)
  WaitTime(1)
  EndEmotion(local1.RONNY)
  WaitTime(0.5)
  SetUnitDir(local1.RONNY, 1)
  WaitTime(1.5)
  SetUnitDir(local1.RONNY, 0)
  WaitTime(0.7)
  StartEmotion(local1.RONNY, 5)
  WaitTime(1.5)
  EndEmotion(local1.RONNY)
  WaitTime(0.7)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(3)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    WaitTime(0.2)
    StartEmotion(0, 17)
    WaitTime(1.5)
    EndEmotion(0)
    WaitTime(0.5)
    SetMes(4)
    WaitTime(0.5)
    WaitTime(0.2)
    StartEmotion(local1.RONNY, 2)
    WaitTime(1.2)
    EndEmotion(local1.RONNY)
    WaitTime(0.2)
    SetMes(5)
    WaitTime(0.5)
    OnGameFlag(411)
    SetQuestID(3)
  else
    SetMes(6)
    WaitTime(0.5)
    SetMes(7)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RONNY)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(410)
  UpdateOrderAble(2)
  ChangeMapDefaultPos(47, 0, 0)
  if CheckGameFlag(411) == true then
    ChangeScript("/script/quest/bar_04.lbn")
    return
  else
    ChangeScript("/script/quest/bar_05.lbn")
    return
  end
end
