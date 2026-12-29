do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0012c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 12
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25 + 0.5
  DispExtraCharacter(false)
  local1.DARCOS = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.DARCOS, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ダコステン ", "Daksten　", "Daksten　", local1.DARCOS)
  local2, local3, local4 = GetUnitPos(local1.DARCOS)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.DARCOS, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.DARCOS)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.DARCOS, 0, 0.9)
  PlaySe(41)
  WaitTime(1)
  StartEmotion(local1.DARCOS, 22)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(local1.DARCOS)
  SetMes(2)
  WaitTime(0.5)
  local local6 = 21
  local local7 = 10
  SubItem(1, local6, local7)
  AddMoney(6000)
  PlaySe(32, 127)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  AddClearQuestCnt()
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.DARCOS)
  ClearTalkInfo()
  DispExtraCharacter(true)
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(505)
  UpdateOrderAble(1)
  ChangeMapDefaultPos(42, 0, 0)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
