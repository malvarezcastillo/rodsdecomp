do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0018h.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1015-1029
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 9
  DispExtraCharacter(false)
  local1.RISH = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.RISH, 0, 0, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リッシュ ", "Rich　", "Rich　", local1.RISH)
  local2, local3, local4 = GetUnitPos(local1.RISH)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RISH, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.RISH)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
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
  SetBranch(0)
  SetMes(4)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(5)
    WaitTime(0.5)
    StartAutoEmotion(local1.RISH, 2, 1)
    WaitTime(0.5)
    SetMes(6)
    WaitTime(0.5)
    AddItem(22, 10, 1)
    PlaySe(4, 127)
    SetMes(9)
    WaitTime(0.5)
    WaitTime(0.5)
    OnGameFlag(529)
  else
    SetMes(7)
    WaitTime(0.5)
    SetMes(8)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RISH)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(528)
  SetQuestID(18)
  UpdateOrderAble(3)
  ChangeMapDefaultPos(85, 0, 0)
  if CheckGameFlag(529) == true then
    ChangeScript("/script/quest/bar_04.lbn")
    return
  else
    ChangeScript("/script/quest/bar_05.lbn")
    return
  end
end
