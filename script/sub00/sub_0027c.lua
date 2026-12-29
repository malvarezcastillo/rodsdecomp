do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0027c.msg")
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

  local1.CLIANT_UNITID = 3
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25
  DispExtraCharacter(false)
  local1.LIME = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.LIME, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ライム ", "Lime　", "Lime　", local1.LIME)
  local2, local3, local4 = GetUnitPos(local1.LIME)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.LIME, 0)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.LIME)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.LIME, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  SubItem(22, 14, 1)
  AddMoney(1000)
  PlaySe(32, 127)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.5)
  AddClearQuestCnt()
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LIME)
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(574)
  UpdateOrderAble(4)
  ChangeMapDefaultPos(86, 0, 0)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
