do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 997-1001
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1005-1017
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1021-1175
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(unit3)
    if local1.a > local1.aa then
      if local1.a > local1.aaa then
        local1.ax1 = local1.a
      else
        local1.ax1 = local1.aaa
      end
    elseif local1.aaa > local1.aa then
      local1.ax1 = local1.aaa
    else
      local1.ax1 = local1.aa
    end
    if local1.a < local1.aa then
      if local1.a < local1.aaa then
        local1.ax2 = local1.a
      else
        local1.ax2 = local1.aaa
      end
    elseif local1.aaa < local1.aa then
      local1.ax2 = local1.aaa
    else
      local1.ax2 = local1.aa
    end
    if local1.b > local1.bb then
      if local1.b > local1.bbb then
        local1.by1 = local1.b
      else
        local1.by1 = local1.bbb
      end
    elseif local1.bbb > local1.bb then
      local1.by1 = local1.bbb
    else
      local1.by1 = local1.bb
    end
    if local1.b < local1.bb then
      if local1.b < local1.bbb then
        local1.by2 = local1.b
      else
        local1.by2 = local1.bbb
      end
    elseif local1.bbb < local1.bb then
      local1.by2 = local1.bbb
    else
      local1.by2 = local1.bb
    end
    if local1.c > local1.cc then
      if local1.c > local1.ccc then
        local1.cz1 = local1.c
      else
        local1.cz1 = local1.ccc
      end
    elseif local1.ccc > local1.cc then
      local1.cz1 = local1.ccc
    else
      local1.cz1 = local1.cc
    end
    if local1.c < local1.cc then
      if local1.c < local1.ccc then
        local1.cz2 = local1.c
      else
        local1.cz2 = local1.ccc
      end
    elseif local1.ccc < local1.cc then
      local1.cz2 = local1.ccc
    else
      local1.cz2 = local1.cc
    end
    local1.a = (local1.ax1 + local1.ax2) / 2
    local1.b = (local1.by1 + local1.by2) / 2
    local1.c = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1179-1185
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0461.msg")
  EventCameraMode()
  ChangeMap(5, 0, 0)
  DispExtraCharacter(false)
  SetUnitPos(0, 0, -2, 0)
  DispExtraCharacter(false)
  SetCameraPos(1.2, 0.0078, -0.04999999999999999)
  MoveCamera(200, 0.9, 0.0078, -1.25)
  Fadein(true, false, 60)
  WaitFrame(170)
  Fadeout(true, false, 0, 30)
  WaitFade()
  SetCameraPos(-1.5, 0.0078, -0.85)
  MoveCamera(200, -1.5, 0.0078, -0.45)
  Fadein(true, false, 30)
  WaitFrame(170)
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeMap(5, 1, 0)
  DispExtraCharacter(false)
  SetUnitPos(0, 0, -2, 0)
  SetCameraPos(-0.1, 0.0078, -0.45)
  MoveCamera(200, 0.4, 0.0078, 0.04999999999999999)
  Fadein(true, false, 30)
  WaitFrame(170)
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeMap(5, 0, 0)
  DispExtraCharacter(false)
  HideParty(0, true)
  SetLoadUnitExtraFlag(true)
  local1.UNITHERO = LoadUnit(0, 1, 0)
  SetLoadUnitExtraFlag(false)
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 18, 0)
  UnloadParts(local1.UNITHERO, 2)
  UnloadParts(local1.LICIRU, 2)
  local1.no = GetGuildKafra()
  local1.CS = SearchUnitID(20, local1.no)
  SetUnitDisp(local1.CS, true)
  local1.cx, local1.cy, local1.cz = GetUnitPos(local1.CS)
  SetUnitDir(local1.UNITHERO, 1)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.CS, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("？？？ ", "???　", "???　", local1.CS)
  RegistTalkInfoL("カプラ職員", "Kafra Staff　", "Kafra Staff　", local1.CS)
  local1.x, local1.y, local1.z = -0.7999999999999999, 0.0078, 0.19999999999999996
  SetUnitPos(local1.UNITHERO, local1.x, local1.y, local1.z)
  SetUnitPos(local1.HEROINE, local1.x + 0.35, local1.y, local1.z + 0.15)
  SetUnitPos(local1.LICIRU, local1.x + 0.15, local1.y, local1.z + 0.35)
  SetUnitPos(local1.CS, 0.4, 0.0078, 1.4)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25 - 0.3)
  MoveCameraToUnit(local1.UNITHERO, 120)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.7)
  SetEventMoveSpeedRate(local1.HEROINE, 0.6)
  SetEventMoveSpeedRate(local1.LICIRU, 0.6)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(43)
  Fadein(true, false, 60)
  StartEmotion(local1.UNITHERO, 22)
  SetMesAsync(0)
  WaitMes()
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  MoveCameraBetween3(local1.UNITHERO, local1.HEROINE, local1.LICIRU, 15)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 2, 96, true)
  SetMes(1)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 17)
  PlaySe(518)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  EndEmotion(local1.LICIRU)
  SetMes(18)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.CS)
  MoveCamera(60, local1.x - 0, local1.y, local1.z + -0.25 - 0)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local1.CS, 2)
  WaitTime(0.5)
  SetUnitDir(local1.CS, 3)
  WaitTime(0.5)
  SetUnitDir(local1.CS, 0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.CS, 3)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  MoveCameraBetween(local1.HEROINE, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.LICIRU, 1)
  StartEmotion(local1.UNITHERO, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  MoveCameraToUnit(local1.CS, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  MoveCamera(60, -0.2, 0, -0.2, true)
  MoveUnit(local1.UNITHERO, local1.x - 0.3, local1.y, local1.z - 0.3)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  local1.x, local1.y, local1.z = local1.x - 0.2, local1.y, local1.z - 0.2
  SetUnitPos(local1.HEROINE, local1.x, local1.y, local1.z)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x, local1.y, local1.z = local1.x - 0.2, local1.y, local1.z - 0.2
  SetUnitPos(local1.LICIRU, local1.x, local1.y, local1.z)
  WaitTime(0.5)
  SetMesAsync(6)
  WaitTime(0.7)
  local1.x, local1.y, local1.z = GetUnitPos(local1.CS)
  MoveUnit(local1.HEROINE, local1.x - 0.3 - 0.1, local1.y, local1.z - 0.3 - 0.3)
  MoveUnit(local1.LICIRU, local1.x - 0.3 - 0.3, local1.y, local1.z - 0.3 - 0.1)
  WaitMoveUnit(local1.UNITHERO)
  WaitMes()
  WaitTime(0.5)
  MoveCameraToUnit(local1.CS, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 0, 1, 96, true)
  MoveCameraBetween(local1.UNITHERO, local1.CS, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  MoveCameraToUnit(local1.CS, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  MoveCameraBetween(local1.UNITHERO, local1.CS, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  MoveCameraToUnit(local1.CS, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  MoveCameraBetween(local1.UNITHERO, local1.CS, 30)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 22)
  SetMes(17)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  Fadeout(true, false, 0, 60)
  StopBgm(120)
  WaitFrame(120)
  WaitFade()
  WaitFrame(30)
  SetGameProgress(500)
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.UNITHERO)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  PartyIn(0, 0)
  CharCameraMode(0)
  DispExtraCharacter(true)
  HideParty(0, false)
  AddGuildFame(200)
  SetUnitPos(local1.CS, local1.cx, local1.cy, local1.cz)
  SetUnitDir(local1.CS, 1)
  SetFieldBgmNo(9)
  PlayBgm(9)
  ChangeScript("/script/event/evt_0500.lbn")
  do return end
  DispExtraCharacter(true)
  Fadein(true, true, 60)
  WaitFade()
end
