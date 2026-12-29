Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 998-1029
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

  local function GetMidpoint(unit1, unit2) -- lines 1031-1038
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local local4, local5, local6
  LoadMesData("s0080g.msg")
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitPos(0, 4.04, 0.0078, -3.372)
  SetUnitDir(0, 3)
  HideParty(1, true)
  HideParty(2, true)
  DPRINT("before setting camera")
  local1.BOSS = LoadUnit(19, 62)
  local4, local5, local6 = GetUnitPos(0)
  SetUnitPos(local1.BOSS, local4 - 0.4, local5, local6 - 0.2)
  SetUnitDir(local1.BOSS, 3)
  SetUnitScriptFile(local1.BOSS, "/script/sub03/sub_0080h.lbn")
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  local4, local5, local6 = GetMidpoint(0, local1.BOSS)
  SetCameraPos(local4, local5, local6 + -0.25)
  SetUnitAlpha(local1.BOSS, 0, 1)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetUnitAlpha(local1.BOSS, 1, 1)
  WaitTime(1)
  SetUnitAlpha(local1.BOSS, 0, 1)
  WaitTime(1)
  SetUnitAlpha(local1.BOSS, 1, 1)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  PlaySe(54)
  WaitTime(0.5)
  SetUnitDir(local1.BOSS, 1)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
