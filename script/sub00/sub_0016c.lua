do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0016c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 7
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25
  DispExtraCharacter(false)
  local1.SAHAV = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.SAHAV, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("サハブ ", "Sa'ab　", "Sa'ab　", local1.SAHAV)
  local2, local3, local4 = GetUnitPos(local1.SAHAV)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.SAHAV, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.SAHAV)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x + 0.07 - 0.13, local1.y + 0.25, local1.z + 0.05, 2, 236)
  PlaySe(115, 60)
  WaitTime(1)
  StartAutoEmotion(local1.SAHAV, 22, 1)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(0.4)
  StartEmotion(local1.SAHAV, 22)
  SetMes(7)
  WaitTime(0.5)
  EndEmotion(local1.SAHAV)
  local1.COUNT = 0
  local1.NUM = 10
  local1.INDEX = 12
  if GetItemNum(1, local1.INDEX) >= local1.NUM then
    SubItem(1, local1.INDEX, local1.NUM)
    local1.COUNT = local1.COUNT + 1
    DPRINT(local1.COUNT)
  end
  local1.INDEX = 16
  if GetItemNum(1, local1.INDEX) >= local1.NUM then
    SubItem(1, local1.INDEX, local1.NUM)
    local1.COUNT = local1.COUNT + 1
    DPRINT(local1.COUNT)
  end
  local1.INDEX = 11
  if GetItemNum(1, local1.INDEX) >= local1.NUM then
    SubItem(1, local1.INDEX, local1.NUM)
    local1.COUNT = local1.COUNT + 1
    DPRINT(local1.COUNT)
  end
  if local1.COUNT >= 3 then
    OnGameFlag(520)
    AddMoney(10000)
    PlaySe(32, 127)
    SetMes(13)
    WaitTime(0.5)
  elseif local1.COUNT >= 2 then
    OnGameFlag(521)
    AddMoney(4000)
    PlaySe(32, 127)
    SetMes(12)
    WaitTime(0.5)
  elseif local1.COUNT >= 1 then
    OnGameFlag(522)
    AddMoney(2000)
    PlaySe(32, 127)
    SetMes(11)
    WaitTime(0.5)
  end
  DPRINT(local1.COUNT)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(0, 5, 1)
  WaitTime(1.5)
  SetMes(10)
  WaitTime(0.5)
  AddClearQuestCnt()
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.SAHAV)
  ClearTalkInfo()
  DispExtraCharacter(true)
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(522)
  UpdateOrderAble(3)
  ChangeMapDefaultPos(85, 0, 0)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
