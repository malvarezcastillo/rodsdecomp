do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0029c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1001-1008
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 30
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25
  DispExtraCharacter(false)
  local1.VORGE = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.VORGE, local1.X + 0.3, local1.Y, local1.Z + 0.1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ベント ", "Brent　", "Brent　", local1.VORGE)
  local2, local3, local4 = GetUnitPos(local1.VORGE)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.25)
  SetUnitDir(0, 3)
  SetUnitDir(local1.VORGE, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.VORGE)
  SetCameraPos(local2, local3, local4 - 0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  Fadein(false, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.VORGE, 2, 2)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SubItem(1, 34, 1)
  AddMoney(10000)
  PlaySe(32, 127)
  SetMes(4)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.VORGE)
  ClearTalkInfo()
  DispExtraCharacter(true)
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(590)
  UpdateOrderAble(4)
  ChangeMapDefaultPos(86, 0, 0)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
