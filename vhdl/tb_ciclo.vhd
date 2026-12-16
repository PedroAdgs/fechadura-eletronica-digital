library ieee;
use ieee.std_logic_1164.all;
use std.env.all;

entity tb_ciclo is
end entity;

architecture teste of tb_ciclo is
    signal id : std_logic_vector(11 downto 0) := x"000";
    signal conf : std_logic_vector(3 downto 0) := x"0";
    signal par, valid_scan, btn_exit, tamper : std_logic := '0';
    signal door_closed : std_logic := '1';
    signal auth, unlock, alarm, par_err : std_logic;
    signal user_n : std_logic_vector(7 downto 0);
    signal seg : std_logic_vector(6 downto 0);
begin
    dut : entity work.fechadura
        port map (
            id => id, conf => conf, thresh => x"9", par => par,
            valid_scan => valid_scan, btn_exit => btn_exit, door_closed => door_closed,
            tamper => tamper, diff => open, carry => open, id_ok => open, e_par => open,
            auth => auth, unlock => unlock, alarm => alarm, par_err => par_err,
            user_n => user_n, seg => seg
        );

    process
    begin
        -- Preparação do quadro com o mesmo espaçamento usado pela ponte.
        id <= x"005";
        conf <= x"9";
        wait for 1 ms;
        assert unlock = '0' and user_n = x"FF" and seg = "0000000"
            report "Dados ainda inativos comandaram a saida" severity failure;

        valid_scan <= '1';
        wait for 1 us;
        assert auth = '1' and unlock = '1' and user_n = x"DF" and alarm = '0'
            report "Janela de leitura no limiar" severity failure;

        tamper <= '1';
        wait for 1 us;
        assert auth = '1' and unlock = '0' and alarm = '1'
            report "Tamper deve vencer a autorizacao" severity failure;

        tamper <= '0';
        door_closed <= '0';
        wait for 1 us;
        assert unlock = '0' and alarm = '0'
            report "Abertura durante a janela" severity failure;

        valid_scan <= '0';
        wait for 1 ms;
        assert unlock = '0' and alarm = '1' and seg = "0000000" and user_n = x"FF"
            report "Expiracao com porta aberta e dados ainda presentes" severity failure;

        id <= x"000";
        conf <= x"0";
        par <= '1';
        door_closed <= '1';
        wait for 1 us;
        assert unlock = '0' and alarm = '0' and par_err = '0'
            report "Falha de comunicacao com VALID_SCAN baixo" severity failure;

        btn_exit <= '1';
        wait for 1 us;
        assert unlock = '1' and auth = '0' and alarm = '0'
            report "Botao deve funcionar com a ponte inativa" severity failure;
        report "Ciclo de leitura, expiracao e botoeira verificado";
        finish;
    end process;
end architecture;
