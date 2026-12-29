do
  local local1 = {}
  ChangeMap(0, 8, 0)
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0079e.msg")

  local function MoveCameraToUnit(unit, duration) -- lines 1019-1023
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1027-1039
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1043-1049
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function JumpUnit(unit, height) -- lines 1053-1075
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  DispExtraCharacter(false)
  local1.OTTAR = SearchUnitID(20, 56)
  SetUnitDisp(local1.OTTAR, true)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("オッタル ", "Attar　", "Attar　", local1.OTTAR)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OTTAR)
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.OTTAR, 1)
  MoveCameraBetween(0, local1.OTTAR, 1)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local1.OTTAR, 22)
  JumpUnit(local1.OTTAR, 0.4)
  JumpUnit(local1.OTTAR, 0.4)
  SetMes(0)
  WaitTime(0.5)
  EndEmotion(local1.OTTAR)
  SetMes(1)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTAR, 17, 1)
  PlaySe(53)
  WaitTime(1)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTAR, 5, 0.9)
  PlaySe(55)
  WaitTime(1)
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTAR, 2, 1)
  WaitTime(1)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTAR, 11, 1.5)
  PlaySe(52)
  WaitTime(1.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTAR, 11, 1.5)
  PlaySe(52)
  WaitTime(1.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(29)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(30)
    WaitTime(0.5)
    StartAutoEmotion(local1.OTTAR, 2, 1)
    WaitTime(1)
    SetMes(31)
    WaitTime(0.5)
    SetMes(32)
    WaitTime(0.5)
    SetMes(33)
    WaitTime(0.5)
    StartAutoEmotion(local1.OTTAR, 8, 1)
    PlaySe(41)
    WaitTime(1)
    OnGameFlag(1599)
    SetQuestID(79)
    SetQuestTown(0)
  else
    SetMes(34)
    WaitTime(0.5)
    SetMes(35)
    WaitTime(0.5)
    SetMes(36)
    WaitTime(0.5)
    SetMes(37)
    WaitTime(0.5)
    OnGameFlag(1601)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.OTTAR)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(1598)
  OffGameFlag(1603)
  OffGameFlag(1602)
  UpdateOrderAble(0)
  ChangeMapDefaultPos(82, 0, 0)
  if CheckGameFlag(1599) == true then
    ChangeScript("/script/quest/bar_04.lbn")
    return
  else
    ChangeScript("/script/quest/bar_05.lbn")
    return
  end
end
