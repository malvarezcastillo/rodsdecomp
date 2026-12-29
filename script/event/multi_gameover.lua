Fadeout(true, true, 0, 30)
WaitFade()
MultiStart(5)
if GetMultiDungeonEnd() == 0 then
  EnterMultiDungeon()
  Fadein(true, true, 30)
  WaitFade()
elseif GetMultiDungeonEnd() == 1 then
  EnterMultiDungeon()
  Fadein(true, true, 30)
  WaitFade()
end
