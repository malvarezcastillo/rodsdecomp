do
  local local1 = {}
  local local2, local3, local4

  local function MoveCameraToUnit(unit, duration) -- lines 997-1001
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0006c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1021-1035
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 50
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25 + 0.5
  DispExtraCharacter(false)
  local1.SHIBA = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.SHIBA, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("シバ ", "Shiva　", "Shiva　", local1.SHIBA)
  local2, local3, local4 = GetUnitPos(local1.SHIBA)
  SetUnitPos(0, local2 - 0.25, local3, local4 + 0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.SHIBA, 0)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.SHIBA)
  SetCameraPos(local2, local3, local4 - 0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local1.SHIBA, 2, 96, true)
  WaitTime(1)
  EndEmotion(local1.SHIBA)
  SetMes(1)
  WaitTime(0.5)
  local local7 = 10
  local local8 = 1
  SubItem(0, local7, local8)
  AddMoney(150)
  PlaySe(32, 127)
  SetMes(5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.3)
  StartEmotion(local1.SHIBA, 2, 96, true)
  WaitTime(1)
  EndEmotion(local1.SHIBA)
  SetMes(3)
  WaitTime(0.5)
  MoveUnit(local1.SHIBA, 0.7, 0, 0, true)
  WaitMoveUnit(local1.SHIBA)
  MoveCameraToUnit(0, 45)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  SetMes(4)
  WaitTime(0.5)
  AddClearQuestCnt()
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.SHIBA)
  ClearTalkInfo()
  DispExtraCharacter(true)
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(427)
  UpdateOrderAble(0)
  ChangeMapDefaultPos(82, 0, 0)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
