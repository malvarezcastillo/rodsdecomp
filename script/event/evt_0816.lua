Fadeout(false, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function local2(arg1, arg2) -- lines 998-1000
    local1.a1, local1.b1, local1.c1 = GetUnitPos(arg1)
    MoveCamera(arg2, local1.a1, local1.b1, local1.c1 + 0.15 + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1003-1080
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
    local1.ra = (local1.ax1 + local1.ax2) / 2
    local1.rb = (local1.by1 + local1.by2) / 2
    local1.rc = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1082-1085
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1087-1118
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local1.camera = GetCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  ChangeCameraDist(120)
  local1.VISERUK = LoadUnit(3, 5)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 0, 0.0078, -3)
  SetUnitPos(local1.VISERUK, 0, 0.0078, -3)
  SetUnitPos(local1.LICIRU, 0, 0.0078, -3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetCameraToUnit(0)
  SetCameraPos(0, 0.0078, 0)
  OnGameFlag(4000)
  LoadMesData("d0816.msg")
  WaitTime(1)
  PlayBgm(12)
  SetFieldBgmNo(12)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  SetUnitPos(local1.LICIRU, 0, 0.0078, -0.9)
  SetUnitPos(0, 0.5, 0.0078, -1.5)
  SetUnitPos(local1.VISERUK, -0.5, 0.0078, -1.5)
  MoveUnit(local1.LICIRU, 0, 0, 1.3, true)
  WaitTime(0.5)
  MoveUnit(0, -0.1, 0, 1.6, true)
  WaitTime(0.5)
  MoveUnit(local1.VISERUK, 0.2, 0, 1.35, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.LICIRU)
  WaitMoveUnit(local1.VISERUK)
  WaitTime(0.5)
  MoveCamera(30, 0, 0.0078, 1.4)
  WaitMoveCamera()
  WaitTime(1)
  MoveCameraBetween3(0, local1.LICIRU, local1.VISERUK, 50)
  WaitMoveCamera()
  StartEmotion(local1.LICIRU, 22)
  SetUnitDir(local1.LICIRU, 3)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(1)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  SetMes(0)
  StartEmotion(0, 22)
  MoveUnit(0, -0.2, 0, -0.05, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(1)
  EndEmotion(0)
  local2(local1.VISERUK, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.LICIRU)
  PlacePartyNearHero()
  OffGameFlag(4000)
  HideParty(1, false)
  HideParty(2, false)
  OnGameFlag(70)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  Fadein(true, true, 60)
end
