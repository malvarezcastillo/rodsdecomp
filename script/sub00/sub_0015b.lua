do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0015b.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 40
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25
  DispExtraCharacter(false)
  local1.DOGRL = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.DOGRL, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ドグルル ", "Dogerel　", "Dogerel　", local1.DOGRL)
  local2, local3, local4 = GetUnitPos(local1.DOGRL)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.DOGRL, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.DOGRL)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x + 0.07 - 0.1, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  SetMes(2)
  WaitTime(0.5)
  local local6 = 28
  local local7 = 1
  SubItem(1, local6, local7)
  AddMoney(3000)
  PlaySe(32, 127)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  AddGuildFame(5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.DOGRL)
  ClearTalkInfo()
  DispExtraCharacter(true)
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(517)
  OffGameFlag(516)
  OffGameFlag(930)
  UpdateOrderAble(1)
  ChangeMapDefaultPos(42, 0, 0)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
