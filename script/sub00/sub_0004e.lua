do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0004e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 33
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.5
  DispExtraCharacter(false)
  local1.OWNER = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.OWNER, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("酒場のオーナー", "Tavern Master　", "Tavern Master　", local1.OWNER)
  local2, local3, local4 = GetUnitPos(local1.OWNER)
  SetUnitPos(0, local2 + 0.2, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.OWNER, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.OWNER)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.3)
  StartAutoEmotion(0, 14, 1)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.3)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(0, 1, 96)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(0)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.3)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartEmotion(0, 1, 96)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(0)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(0.3)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(0.3)
  SetMes(8)
  WaitTime(0.5)
  SetBranch(0)
  WaitTime(0.3)
  SetMes(9)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    WaitTime(0.3)
    SetMes(10)
    WaitTime(0.5)
    WaitTime(0.3)
    SetMes(11)
    WaitTime(0.5)
    OnGameFlag(416)
  else
    SetMes(12)
    WaitTime(0.5)
    SetMes(13)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.OWNER)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(2)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(415)
  SetQuestID(4)
  UpdateOrderAble(2)
  ChangeMapDefaultPos(47, 0, 0)
  if CheckGameFlag(416) == true then
    ChangeScript("/script/quest/bar_04.lbn")
    return
  else
    ChangeScript("/script/quest/bar_05.lbn")
    return
  end
end
