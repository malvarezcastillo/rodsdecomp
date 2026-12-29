do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0017c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1000-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1009-1011
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local1.CLIANT_UNITID = 6
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25 + 0.5
  local1.X = local1.X - 0.5
  DispExtraCharacter(false)
  local1.KAREN = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.KAREN, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("カレン ", "Karen　", "Karen　", local1.KAREN)
  local2, local3, local4 = GetUnitPos(local1.KAREN)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.KAREN, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.KAREN)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local1.KAREN, 22)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(local1.KAREN)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SubItem(22, 9, 1)
  AddItem(22, 45, 1)
  PlaySe(4, 127)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(0.2)
  SetMes(4)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  WaitTime(1)
  UnloadUnit(local1.KAREN)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  MoveCameraToUnit(0, 60)
  SetUnitDir(0, 1)
  SetMes(5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  AddClearQuestCnt()
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(525)
  UpdateOrderAble(3)
  ChangeMapDefaultPos(85, 0, 0)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
