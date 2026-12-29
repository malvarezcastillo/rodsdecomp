do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0033e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1015-1029
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function SpinUnit(unit, direction) -- lines 1033-1057
    local local10 = 0
    while local10 < 4 do
      direction = direction + 1
      local10 = local10 + 1
      if direction > 3 then
        direction = 0
      end
      SetUnitDir(unit, direction)
      WaitFrame(5)
    end
  end

  local function local7(arg5, arg6, arg7) -- lines 1059-1095
    local local11 = 0
    while local11 < 4 do
      arg6 = arg6 + 1
      local11 = local11 + 1
      if arg6 > 3 then
        arg6 = 0
      end
      local2, local3, local4 = GetUnitPos(arg5)
      SetUnitPos(arg5, local2 + arg7, local3, local4)
      SetUnitDir(arg5, arg6)
      WaitFrame(2)
      local2, local3, local4 = GetUnitPos(arg5)
      SetUnitPos(arg5, local2 + arg7, local3, local4)
      WaitFrame(2)
    end
  end

  local1.CLIANT_UNITID = 51
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25 + 0.5
  DispExtraCharacter(false)
  local1.SONIA = LoadUnit(20, local1.CLIANT_UNITID)
  local1.PAPA = LoadUnit(20, 28)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ソニア ", "Sonya　", "Sonya　", local1.SONIA)
  RegistTalkInfoL("ソニアの父親", "Sonya's Father　", "Sonya's Father　", local1.PAPA)
  SetUnitPos(local1.SONIA, local1.X, local1.Y, local1.Z)
  local2, local3, local4 = GetUnitPos(local1.SONIA)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitPos(local1.PAPA, local2 - 0.68, local3, local4 + 0.15)
  SetUnitDir(0, 3)
  SetUnitDir(local1.SONIA, 1)
  SetUnitDir(local1.PAPA, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.SONIA)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  StartEmotion(local1.SONIA, 15)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(local1.SONIA)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(1.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(1)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(1)
  SetBgmVolume(0, 120)
  SetMes(17)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1.5)
  PlayBgm(15)
  MoveCamera(30, -0.1, 0, 0, true)
  local local8 = 0
  while local8 < 6 do
    local7(local1.PAPA, 1, 0.01)
    local8 = local8 + 1
  end
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.PAPA)
  local1.ef = CreateEffect(local1.x, local1.y, local1.z, 2, 36, true)
  SpinUnit(local1.PAPA, 1)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SpinUnit(local1.PAPA, 1)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SpinUnit(local1.PAPA, 1)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SpinUnit(local1.PAPA, 1)
  SetMes(23)
  WaitTime(0.5)
  SpinUnit(local1.PAPA, 1)
  SetMes(24)
  WaitTime(0.5)
  SetUnitDir(local1.SONIA, 0)
  SetMes(25)
  WaitTime(0.5)
  SpinUnit(local1.PAPA, 1)
  SetMes(26)
  WaitTime(0.5)
  SpinUnit(local1.PAPA, 1)
  SetMes(27)
  WaitTime(0.5)
  SpinUnit(local1.PAPA, 1)
  SetMes(28)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  SpinUnit(local1.PAPA, 1)
  SetMes(30)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  SpinUnit(local1.PAPA, 1)
  SetMes(32)
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  SetBranch(0)
  SetUnitDir(local1.SONIA, 1)
  SetMes(35)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(36)
    WaitTime(0.5)
    SetMes(37)
    WaitTime(0.5)
    SpinUnit(local1.PAPA, 1)
    SetMes(38)
    WaitTime(0.5)
    SetMes(39)
    WaitTime(0.5)
    SetMes(40)
    WaitTime(0.5)
    SpinUnit(local1.PAPA, 1)
    SetMes(41)
    WaitTime(0.5)
    SetMes(42)
    WaitTime(0.5)
    SetMes(43)
    WaitTime(0.5)
    SetMes(44)
    WaitTime(0.5)
    SpinUnit(local1.PAPA, 1)
    SetMes(45)
    WaitTime(0.5)
    SetMes(46)
    WaitTime(0.5)
    DeleteEffect(local1.ef)
    local local9 = 0
    SetBgmVolume(0, 120)
    while local9 < 6 do
      local7(local1.PAPA, 1, -0.01)
      local9 = local9 + 1
    end
    WaitTime(0.5)
    StartAutoEmotion(0, 5, 1)
    PlaySe(55)
    WaitTime(0.5)
    PlayBgm(13)
    local9, local3, local4 = GetMidpoint(local1.SONIA, 0)
    MoveCamera(30, local9, local3, local4 + -0.25)
    WaitTime(0.2)
    SetMes(47)
    WaitTime(0.5)
    StartAutoEmotion(local1.SONIA, 5, 1)
    PlaySe(55)
    WaitTime(1.5)
    SetMes(48)
    WaitTime(0.5)
    OnGameFlag(721)
    SetQuestID(33)
    SetQuestTown(3)
  else
    SetBgmVolume(64, 120)
    SetMes(49)
    WaitTime(0.5)
    SetMes(50)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  DeleteEffect(local1.ef)
  UnloadUnit(local1.SONIA)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(720)
  UpdateOrderAble(3)
  ChangeMapDefaultPos(85, 0, 0)
  if CheckGameFlag(721) == true then
    ChangeScript("/script/quest/bar_04.lbn")
    return
  else
    ChangeScript("/script/quest/bar_05.lbn")
    return
  end
end
