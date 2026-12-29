do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0007e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 3
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25 + 0.5 + 0.5
  DispExtraCharacter(false)
  local1.SHERRY = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.SHERRY, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("シェリー ", "Sherry　", "Sherry　", local1.SHERRY)
  local2, local3, local4 = GetUnitPos(local1.SHERRY)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.SHERRY, 0)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.SHERRY)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local1.SHERRY, 5, 96, true)
  WaitTime(1)
  EndEmotion(local1.SHERRY)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(1)
  SetMes(2)
  WaitTime(0.5)
  SetBranch(0)
  StartAutoEmotion(local1.SHERRY, 2, 1)
  SetMes(3)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(4)
    WaitTime(0.5)
    StartAutoEmotion(local1.SHERRY, 2, 1)
    SetMes(5)
    WaitTime(0.5)
    SetMes(6)
    WaitTime(0.5)
    OnGameFlag(431)
    SetQuestID(7)
  else
    SetMes(8)
    WaitTime(0.5)
    SetMes(9)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.SHERRY)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(430)
  UpdateOrderAble(0)
  ChangeMapDefaultPos(82, 0, 0)
  if CheckGameFlag(431) == true then
    ChangeScript("/script/quest/bar_04.lbn")
    return
  else
    ChangeScript("/script/quest/bar_05.lbn")
    return
  end
end
