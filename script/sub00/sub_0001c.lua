do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0001c.msg")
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
  SetUnitPos(0, local2 - 0.2, local3, local4 + 0.2)
  SetUnitDir(0, 2)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.MIRICA)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.3)
  StartEmotion(local1.MIRICA, 2)
  WaitTime(1)
  EndEmotion(local1.MIRICA)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local local6 = 0
  local local7 = 10
  SubItem(1, local6, local7)
  AddMoney(600)
  PlaySe(32)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.2)
  SetMes(3)
  WaitTime(0.5)
  AddClearQuestCnt()
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.MIRICA)
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(402)
  OffGameFlag(401)
  OffGameFlag(920)
  StopBgm(120)
  WaitFrame(60)
  UpdateOrderAble(2)
  ChangeMapDefaultPos(47, 0, 0)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
