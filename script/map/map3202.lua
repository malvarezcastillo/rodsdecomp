local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.55
MapInfo.Camera.Z0 = 2.8
MapInfo.Camera.X1 = 7.5
MapInfo.Camera.Z1 = 10
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.6,
  Y0 = -2,
  Z0 = 3,
  X1 = -0.8,
  Y1 = 2,
  Z1 = 10,
  Action = 0,
  MapType = 32,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.5,
  Y0 = -2,
  Z0 = 2.9,
  X1 = 8.5,
  Y1 = 2,
  Z1 = 2.6999999999999997,
  Action = 0,
  MapType = 32,
  MapNo = 3,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(189) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3202.lbn",
    X = 6.7812,
    Y = 0.0078,
    Z = 4.7202
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 2.9658,
  Y = 0.0078,
  Z = 5.6431
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.6838,
  Y = 0.0078,
  Z = 7.8989
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.9397,
  Y = 0.0078,
  Z = 6.677
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.7856,
  Y = 0.0078,
  Z = 7.9929
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.5376,
  Y = 0.0078,
  Z = 5.7371
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 48}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
if CheckGameFlag(1844) == true and CheckGameFlag(1847) == false then
  RegistFieldStartScript("/script/sub04/sub_0090h.lbn")
end
SetFieldBgmNo(7)
